# Circular Buffer Revision Notes: Logical Counters vs Physical Indices

## 1. The basic idea

A **circular buffer** (ring buffer) is a fixed-size array that reuses
its slots in a circular manner.

For a buffer with capacity 8:

``` c
#define CAPACITY 8
uint8_t buffer[CAPACITY];
```

The physical array positions are always:

``` text
0 1 2 3 4 5 6 7
```

A producer writes data into the buffer. A consumer reads data from it.

-   `head`: producer's progress; the next logical write position.
-   `tail`: consumer's progress; the next logical read position.

The important design choice is whether `head` and `tail` store
**physical array indices** or **logical counters**.

## 2. Physical index vs logical counter

### Physical index

A physical index identifies a slot in the array. For capacity 8, it can
only be 0 through 7.

A traditional implementation wraps it explicitly:

``` c
head++;
if (head == CAPACITY) {
    head = 0;
}
```

The index tells us where to access the array, but it does not preserve
how many bytes have been produced or consumed over time.

### Logical counter

A logical counter records cumulative progress:

``` c
head++;
tail++;
```

It is not manually reset when it reaches the array capacity. It may take
values such as 0, 1, 2, ..., 13, 1000, and so on.

The physical array position is derived from the logical counter.

For capacity 8:

``` c
index = logical_counter % CAPACITY;
```

If capacity is a power of two, this can be written:

``` c
index = logical_counter & (CAPACITY - 1);
```

**Remember:** logical counters track progress; physical indices identify
array slots.

## 3. Why logical counters are useful

### Benefit 1: Distinguish empty from full while using every slot

With physical indices alone, these two states can look identical:

  State              Physical head   Physical tail
  ---------------- --------------- ---------------
  Empty                          0               0
  Full (8 bytes)                 0               0

After writing exactly 8 bytes without reading any, the producer wraps
back to physical index 0. The indices alone cannot distinguish this from
the initial empty state.

With logical counters:

  State     Logical head   Logical tail   Occupancy
  ------- -------------- -------------- -----------
  Empty                0              0           0
  Full                 8              0           8

The conditions are straightforward:

``` c
used = head - tail;

if (used == 0) {
    // Empty
}

if (used == CAPACITY) {
    // Full
}
```

A physical-index design can also distinguish these states by maintaining
a count or full flag, or by deliberately leaving one slot unused.
Logical counters avoid needing that extra state for this purpose.

### Benefit 2: Calculate occupancy with one subtraction

Suppose the capacity is 8 and:

``` c
head = 17;
tail = 11;
```

Then:

``` c
used = head - tail;  // 6
free = CAPACITY - used; // 2
```

There are 6 unread bytes and 2 free slots.

The physical positions are:

``` c
write_index = 17 % 8; // 1
read_index  = 11 % 8; // 3
```

Naively subtracting physical indices gives `1 - 3`, which is not the
occupancy. A physical-index implementation needs wrap-aware arithmetic
or an additional count.

### Benefit 3: Enforce the buffer-capacity limit

The producer must never get more than `CAPACITY` bytes ahead of the
consumer:

``` c
used = head - tail;

if (used == CAPACITY) {
    // Buffer full: do not write another byte
}
```

The key invariant is:

``` text
0 <= head - tail <= CAPACITY
```

For unsigned counters, interpret the subtraction using the counter's
modular arithmetic. The invariant must remain true, and the producer
must check for full before writing.

### Benefit 4: Useful diagnostics

Logical counters can show cumulative progress during normal operation:

``` c
head = 100000;  // bytes produced, modulo counter wrap
tail = 99980;   // bytes consumed, modulo counter wrap

pending = head - tail; // 20
```

They help diagnose whether the consumer is falling behind. For
long-running lifetime totals, use separate wider diagnostic counters or
account for counter wrap.

## 4. Worked UART example

Assume a UART receive ring buffer with capacity 8. The UART/ISR is the
producer and an RTOS thread is the consumer.

  Event                       `head`   `tail`   `used = head - tail`
  ------------------------- -------- -------- ----------------------
  Initial                          0        0                      0
  Producer writes 7 bytes          7        0                      7
  Consumer reads 5                 7        5                      2
  Producer writes 6               13        5                      8
  Consumer reads 6                13       11                      2
  Producer writes 4               17       11                      6

At the end:

-   Logical producer progress: 17.
-   Logical consumer progress: 11.
-   Unread bytes: 6.
-   Physical write index: `17 % 8 = 1`.
-   Physical read index: `11 % 8 = 3`.

The logical counters do not imply that the array contains 17 bytes. The
array still contains at most 8 unread bytes.

## 5. What if the consumer never reads?

With `tail = 0`, the producer can successfully write at most 8 bytes.

    Successful writes      `head`   `tail`   `used` State
  ------------------- ----------- -------- -------- --------------------------------------
                    0           0        0        0 Empty
                    1           1        0        1 Space available
                    7           7        0        7 One slot free
                    8           8        0        8 Full
            Next byte   remains 8        0        8 Must reject or apply overflow policy

The producer must not advance `head` or overwrite unread data when the
buffer is full.

Possible overflow policies:

-   **Drop newest:** reject the incoming byte and increment a drop
    counter.
-   **Overwrite oldest:** discard unread data deliberately; requires
    coordinated tail handling.
-   **Flow control:** ask the sender to pause, for example using RTS/CTS
    or protocol-level flow control.
-   **Error reporting:** record overflow and notify higher-level code.

Dropping a byte in software does not stop the UART peripheral from
receiving more bytes. Flow control or sufficient consumer throughput may
be needed to prevent repeated loss.

## 6. Why bitwise AND replaces modulo for power-of-two capacity

For capacity 8:

``` c
index = head % 8;
```

is equivalent to:

``` c
index = head & 7;
```

Because:

``` text
8     = binary 1000
8 - 1 = binary 0111
```

The mask `0111` keeps the lowest three bits.

Example:

``` text
head = 13 = 1101
mask =  7 = 0111
             ----
AND result    0101 = 5
```

Therefore:

``` c
13 % 8 == (13 & 7)  // both are 5
```

General rule:

``` c
index = counter & (CAPACITY - 1);
```

This is valid only when `CAPACITY` is a non-zero power of two.

For capacity 10, `13 % 10` is 3, but `13 & 9` is 9. The mask does not
work.

Check the requirement at compile time:

``` c
_Static_assert(
    CAPACITY != 0 && ((CAPACITY & (CAPACITY - 1)) == 0),
    "CAPACITY must be a non-zero power of two"
);
```

Modern compilers often optimize modulo by a compile-time constant power
of two into equivalent bit operations. Verify generated assembly and
benchmark on the target before claiming a performance improvement.

## 7. Minimal single-producer/single-consumer example

This illustrates the counter and indexing logic:

``` c
#include <stdint.h>
#include <stdbool.h>

#define CAPACITY 8u
#define MASK (CAPACITY - 1u)

_Static_assert(
    CAPACITY != 0u && ((CAPACITY & MASK) == 0u),
    "CAPACITY must be a power of two"
);

typedef struct {
    uint8_t buffer[CAPACITY];
    uint32_t head; // producer-owned logical counter
    uint32_t tail; // consumer-owned logical counter
} ring_buffer_t;

bool ring_buffer_put(ring_buffer_t *rb, uint8_t value)
{
    uint32_t used = rb->head - rb->tail;

    if (used == CAPACITY) {
        return false; // full
    }

    uint32_t index = rb->head & MASK;
    rb->buffer[index] = value;
    rb->head++;

    return true;
}

bool ring_buffer_get(ring_buffer_t *rb, uint8_t *value)
{
    if (rb->head == rb->tail) {
        return false; // empty
    }

    uint32_t index = rb->tail & MASK;
    *value = rb->buffer[index];
    rb->tail++;

    return true;
}
```

### Important production-code warning

This is an educational SPSC example, not a complete portable ISR/thread
synchronization implementation.

For real concurrent use:

-   Ensure `head` and `tail` accesses are atomic on the target.
-   Use suitable acquire/release memory ordering or platform-specific
    barriers.
-   Publish the new `head` only after writing the data.
-   Ensure the consumer reads the data only after observing the
    published `head`.
-   Keep exactly one producer and one consumer unless additional
    synchronization is designed.
-   `volatile` alone does not make operations atomic or establish
    inter-thread memory ordering.
-   Check the target compiler, architecture, and RTOS rules for ISR-safe
    atomics.

## 8. Counter overflow

For `uint32_t`, unsigned arithmetic wraps modulo (2\^{32}):

``` text
UINT32_MAX + 1 -> 0
```

The difference `head - tail` can still represent the correct occupancy
across this wrap, provided the true producer-consumer distance remains
between 0 and `CAPACITY`, and the counter type and access rules are used
consistently.

Example:

``` c
head = 2;
tail = UINT32_MAX - 1u;

// uint32_t arithmetic:
used = head - tail; // 4
```

Do not manually reset counters at the end of the array. The bitmask
handles physical wrap; unsigned arithmetic handles logical-counter wrap.

## 9. Quick revision sheet

  -----------------------------------------------------------------------
  Question                            Answer
  ----------------------------------- -----------------------------------
  What does `head` mean?              Producer's logical progress / next
                                      logical write position

  What does `tail` mean?              Consumer's logical progress / next
                                      logical read position

  What is occupancy?                  `head - tail`

  What is free space?                 `CAPACITY - (head - tail)`

  Empty condition?                    `head == tail`

  Full condition?                     `head - tail == CAPACITY`

  Physical write index?               `head % CAPACITY`, or
                                      `head & (CAPACITY - 1)` for
                                      power-of-two capacity

  Physical read index?                `tail % CAPACITY`, or
                                      `tail & (CAPACITY - 1)` for
                                      power-of-two capacity

  Why logical counters?               Simple occupancy/full/empty
                                      detection and progress tracking

  Can `head` exceed capacity?         Yes; it tracks logical progress,
                                      not array size

  What if consumer never reads?       Buffer becomes full; producer must
                                      not overwrite unread data

  Do counters reset at capacity?      No; they continue and eventually
                                      wrap as unsigned integers

  Does `&` always replace `%`?        No; only for a non-zero
                                      power-of-two capacity
  -----------------------------------------------------------------------

## 10. Core conceptual answer

**Question: Why use monotonically increasing logical counters instead of
physical indices in a ring buffer?**

"We maintain separate logical producer and consumer counters rather than
wrapping the counters themselves at the array capacity. Their difference
gives the number of unread elements, which makes full and empty
detection straightforward and allows all buffer slots to be used without
an extra count or full flag. We derive physical array positions from the
logical counters using modulo, or a bitmask when the capacity is a power
of two. We also enforce the invariant that the producer cannot get more
than the buffer capacity ahead of the consumer."

## 11. Practice questions

1.  Capacity is 8, `head = 13`, `tail = 8`. What is occupancy? What are
    the physical read and write indices?
2.  Capacity is 8, `head = 8`, `tail = 0`. Is the buffer empty or full?
3.  The consumer never reads. What should the producer do when
    `head - tail == 8`?
4.  Why is `head_index - tail_index` not always a correct occupancy
    calculation?
5.  Why does `counter & (CAPACITY - 1)` work for capacity 8 but not
    capacity 10?
6.  What synchronization concerns arise when the producer is a UART ISR
    and the consumer is an RTOS thread?

**One-line memory aid:**

> Logical counters tell us how far producer and consumer have
> progressed; physical indices tell us which array slots to access.
