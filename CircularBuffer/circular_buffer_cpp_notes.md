# Circular Buffers in C++ — Interview & Embedded Systems Notes

## 1. What is a circular buffer?

A **circular buffer**, also called a **ring buffer**, is a fixed-size array treated as if its last element is connected to its first element.

When an index reaches the end, it wraps around to the beginning:

```cpp
nextIndex = (currentIndex + 1) % BUFFER_SIZE;
```

For a buffer of size 5:

| Current index | Next index |
|---:|---:|
| 0 | 1 |
| 1 | 2 |
| 2 | 3 |
| 3 | 4 |
| 4 | 0 |

### Why use one?

Circular buffers are useful when data arrives and is consumed at different rates, especially when memory must be bounded and predictable.

Common embedded applications:

- UART transmit and receive buffers
- Network packet or byte buffering
- Sensor data collection
- Audio streaming
- Producer-consumer communication
- RTOS task communication
- Logging systems

A circular buffer reuses fixed memory and avoids shifting existing elements when an item is removed.

---

## 2. The fundamental state: `buffer`, `head`, `tail`, and `count`

We will use this convention throughout the notes:

- `buffer[]`: stores the elements.
- `head`: index where the **next element will be inserted**.
- `tail`: index from which the **next element will be removed**.
- `count`: number of elements currently stored.

The two main operations are:

- **Push / enqueue:** insert an element at `head`.
- **Pop / dequeue:** remove an element at `tail`.

With a `count` variable:

```cpp
bool isEmpty() const { return count == 0; }
bool isFull()  const { return count == BUFFER_SIZE; }
```

After a successful push:

```cpp
head = (head + 1) % BUFFER_SIZE;
++count;
```

After a successful pop:

```cpp
tail = (tail + 1) % BUFFER_SIZE;
--count;
```

### Example

For a buffer of size 5, after pushing `10`, `20`, and `30`:

```text
Index:  0    1    2    3    4
Data:  10   20   30    -    -

head = 3
tail = 0
count = 3
```

The next insertion goes to index 3. The next removal reads index 0.

After popping `10`, the old value may still physically remain in `buffer[0]`. It is logically no longer part of the buffer: `tail` and `count` define which elements are valid.

---

## 3. Integer circular buffer using a C++ class

A class encapsulates the storage and the operations. The caller does not directly manipulate `head`, `tail`, or `count`.

```cpp
#include <iostream>

constexpr int BUFFER_SIZE = 5;

class IntCircularBuffer
{
private:
    int buffer[BUFFER_SIZE];
    int head;
    int tail;
    int count;

public:
    IntCircularBuffer()
        : head(0), tail(0), count(0)
    {
    }

    bool push(int value)
    {
        if (count == BUFFER_SIZE)
            return false;

        buffer[head] = value;
        head = (head + 1) % BUFFER_SIZE;
        ++count;

        return true;
    }

    bool pop(int& value)
    {
        if (count == 0)
            return false;

        value = buffer[tail];
        tail = (tail + 1) % BUFFER_SIZE;
        --count;

        return true;
    }

    bool isEmpty() const
    {
        return count == 0;
    }

    bool isFull() const
    {
        return count == BUFFER_SIZE;
    }

    int size() const
    {
        return count;
    }
};

int main()
{
    IntCircularBuffer cb;

    cb.push(10);
    cb.push(20);
    cb.push(30);

    int value;
    while (cb.pop(value))
        std::cout << value << '\\n';
}
```

### Important C++ details

- `private` protects internal state from direct external modification.
- `public` exposes the operations users need.
- The constructor initializes the indices and count automatically; a separate `init()` function is not required.
- `pop(int& value)` writes the removed value into the caller's variable.
- `isEmpty() const` and `isFull() const` promise not to modify the object.

---

## 4. Character circular buffer

A character buffer is useful for receiving serial data, such as UART bytes. The algorithm is unchanged; only the element type changes.

```cpp
constexpr int CHAR_BUFFER_SIZE = 8;

class CharCircularBuffer
{
private:
    char buffer[CHAR_BUFFER_SIZE];
    int head = 0;
    int tail = 0;
    int count = 0;

public:
    bool push(char value)
    {
        if (count == CHAR_BUFFER_SIZE)
            return false;

        buffer[head] = value;
        head = (head + 1) % CHAR_BUFFER_SIZE;
        ++count;

        return true;
    }

    bool pop(char& value)
    {
        if (count == 0)
            return false;

        value = buffer[tail];
        tail = (tail + 1) % CHAR_BUFFER_SIZE;
        --count;

        return true;
    }
};
```

Example:

```cpp
CharCircularBuffer rxBuffer;

rxBuffer.push('H');
rxBuffer.push('E');
rxBuffer.push('L');
rxBuffer.push('L');
rxBuffer.push('O');

char ch;
while (rxBuffer.pop(ch))
    std::cout << ch;  // HELLO
```

### UART receive example

A typical data flow is:

1. UART hardware receives a byte.
2. The UART interrupt handler (ISR) reads the byte.
3. The ISR pushes it into a receive ring buffer.
4. An application task later pops and processes bytes.

This allows the application to process data later instead of doing all processing inside the interrupt handler.

**Concurrency warning:** If an ISR produces data while a task consumes it, the simple class above is not automatically thread-safe or ISR-safe. Shared state and synchronization must be designed for the target MCU, compiler, and RTOS.

---

## 5. Structure circular buffer

A circular buffer can store complete records, not just primitive types.

Example sensor record:

```cpp
struct SensorData
{
    int sensorId;
    float temperature;
    unsigned int timestamp;
};
```

Class implementation:

```cpp
constexpr int SENSOR_BUFFER_SIZE = 5;

class SensorCircularBuffer
{
private:
    SensorData buffer[SENSOR_BUFFER_SIZE];
    int head = 0;
    int tail = 0;
    int count = 0;

public:
    bool push(const SensorData& data)
    {
        if (count == SENSOR_BUFFER_SIZE)
            return false;

        buffer[head] = data;
        head = (head + 1) % SENSOR_BUFFER_SIZE;
        ++count;

        return true;
    }

    bool pop(SensorData& data)
    {
        if (count == 0)
            return false;

        data = buffer[tail];
        tail = (tail + 1) % SENSOR_BUFFER_SIZE;
        --count;

        return true;
    }
};
```

Usage:

```cpp
SensorCircularBuffer sensorBuffer;

SensorData s1{101, 28.5f, 1000};
SensorData s2{102, 29.5f, 2000};

sensorBuffer.push(s1);
sensorBuffer.push(s2);

SensorData received{};
while (sensorBuffer.pop(received))
{
    std::cout << received.sensorId << ' '
              << received.temperature << '\\n';
}
```

The structure is copied into the buffer by assignment. The buffer stores its own record; it does not merely store a reference to the caller's object.

---

## 6. Why use `const T&` for `push()`?

Consider:

```cpp
bool push(const SensorData& data);
```

This means:

1. `data` is a reference, so there is no separate `SensorData` copy just to pass the argument into the function.
2. `const` prevents the function from modifying the caller's object through this reference.
3. Both const and non-const objects can be passed.

This is allowed:

```cpp
SensorData s1{101, 28.5f, 1000};
const SensorData s2{102, 29.5f, 2000};

push(s1);  // OK
push(s2);  // OK
```

This is not allowed inside the function:

```cpp
bool push(const SensorData& data)
{
    data.temperature = 50.0f;  // Compilation error
    return true;
}
```

But this is allowed:

```cpp
buffer[head] = data;
```

Why? The function reads from `data` and writes to the separate destination object in the buffer.

### Compare parameter forms

| Parameter | Copy at function entry? | Can modify caller's original through parameter? | Accepts a const object? |
|---|---|---|---|
| `SensorData data` | Yes | No | Yes |
| `SensorData& data` | No | Yes | No |
| `const SensorData& data` | No | No | Yes |

A non-const reference cannot bind to a const object because that would allow the function to modify an object declared const.

### Copy versus original

```cpp
void update(const SensorData& data)
{
    SensorData copy = data;       // Makes an independent copy
    copy.temperature = 50.0f;     // OK

    data.temperature = 60.0f;     // Error: data is const
}
```

---

## 7. Can a circular buffer use all array positions without `count`?

Yes. There are three common designs.

### Approach A: `head`, `tail`, and `count`

```cpp
empty = (count == 0);
full  = (count == BUFFER_SIZE);
```

For an array of size 5:

- Usable capacity: 5
- State variables: three (`head`, `tail`, `count`)

This is easy to reason about and uses every slot.

### Approach B: Only `head` and `tail` — reserve one slot

```cpp
bool isEmpty() const
{
    return head == tail;
}

bool isFull() const
{
    return (head + 1) % BUFFER_SIZE == tail;
}
```

For an array of size 5:

- Usable capacity: 4
- State variables: two (`head`, `tail`)
- One slot is always left unused to distinguish full from empty.

#### Why is one slot lost?

Suppose the buffer has size 5 and initially:

```text
head = 0
tail = 0
```

The buffer is empty.

If all five elements are inserted, `head` wraps around to index 0:

```text
head = 0
tail = 0
```

That is exactly the same index state as the empty buffer. With only `head` and `tail`, the program cannot distinguish the two cases.

Therefore, the implementation refuses an insertion when the next head position would equal tail:

```cpp
(head + 1) % BUFFER_SIZE == tail
```

When `head = 4`, `tail = 0`, and size is 5:

```text
(4 + 1) % 5 == 0
0 == tail
```

The buffer is considered full before the fifth insertion. Only four elements can be stored.

The reserved slot is not permanently index 4; it moves around as the indices advance.

### Approach C: `head`, `tail`, and a `full` flag

This uses every slot without maintaining a count.

```cpp
constexpr int SIZE = 5;

class FlagCircularBuffer
{
private:
    int buffer[SIZE];
    int head = 0;
    int tail = 0;
    bool full = false;

public:
    bool isEmpty() const
    {
        return head == tail && !full;
    }

    bool isFull() const
    {
        return full;
    }

    bool push(int value)
    {
        if (isFull())
            return false;

        buffer[head] = value;
        head = (head + 1) % SIZE;

        full = (head == tail);
        return true;
    }

    bool pop(int& value)
    {
        if (isEmpty())
            return false;

        value = buffer[tail];
        tail = (tail + 1) % SIZE;

        full = false;
        return true;
    }
};
```

For an array of size 5:

- Usable capacity: 5
- State variables: `head`, `tail`, and `full`

When `head == tail`, the `full` flag distinguishes the states:

- `full == false`: empty
- `full == true`: full

### Comparison

| Design | State variables | Usable capacity for size 5 |
|---|---|---:|
| Head + tail + count | 3 | 5 |
| Head + tail | 2 | 4 |
| Head + tail + full flag | 3 | 5 |

The sacrificed slot is not a hardware limitation. It is a design choice that lets two indices distinguish full from empty.

---

## 8. Why use a C++ class instead of standalone C-style functions?

A class is a natural C++ design for a circular buffer:

- It keeps the array and its state together.
- It hides implementation details using `private`.
- It exposes a small public API such as `push()`, `pop()`, `isFull()`, and `isEmpty()`.
- A constructor initializes the object.
- Callers cannot accidentally change internal indices directly.

A `struct` in C++ can also have member functions and access control. The key difference between `struct` and `class` is their default access: `struct` members are public by default; `class` members are private by default. Both can support constructors, methods, and templates.

---

## 9. Avoid duplicating three classes: use a template

The integer, character, and structure implementations have the same algorithm. Only the element type and capacity differ.

A class template allows one implementation to support all three.

```cpp
#include <cstddef>

template<typename T, std::size_t SIZE>
class CircularBuffer
{
    static_assert(SIZE > 0, "Buffer size must be greater than zero");

private:
    T buffer[SIZE]{};
    std::size_t head = 0;
    std::size_t tail = 0;
    std::size_t count = 0;

public:
    bool push(const T& value)
    {
        if (count == SIZE)
            return false;

        buffer[head] = value;
        head = (head + 1) % SIZE;
        ++count;

        return true;
    }

    bool pop(T& value)
    {
        if (count == 0)
            return false;

        value = buffer[tail];
        tail = (tail + 1) % SIZE;
        --count;

        return true;
    }

    bool isEmpty() const
    {
        return count == 0;
    }

    bool isFull() const
    {
        return count == SIZE;
    }

    std::size_t size() const
    {
        return count;
    }

    static constexpr std::size_t capacity()
    {
        return SIZE;
    }
};
```

Usage:

```cpp
struct SensorData
{
    int id;
    float temperature;
};

CircularBuffer<int, 5> intBuffer;
CircularBuffer<char, 8> charBuffer;
CircularBuffer<SensorData, 10> sensorBuffer;

intBuffer.push(42);
charBuffer.push('A');

SensorData sensor{101, 28.5f};
sensorBuffer.push(sensor);
```

### What does `template<typename T, std::size_t SIZE>` mean?

- `T` is the element type selected by the user.
- `SIZE` is the capacity selected at compile time.
- `CircularBuffer<int, 5>` creates a buffer of five integers.
- `CircularBuffer<char, 8>` creates a buffer of eight characters.
- `CircularBuffer<SensorData, 10>` creates a buffer of ten sensor records.

This design uses a fixed-size array and does not dynamically allocate memory.

**Note:** This simple template requires `T` to support default construction (because the array is value-initialized) and copy assignment (because `push` and `pop` assign elements). A more advanced implementation can relax these requirements using raw storage and object-lifetime management, but that is a separate topic.

---

## 10. Complexity

For the implementations above:

| Operation | Time complexity |
|---|---|
| Push | O(1) |
| Pop | O(1) |
| Check full | O(1) |
| Check empty | O(1) |
| Get current size | O(1) |

No elements need to be shifted when pushing or popping.

The storage is fixed-size. In the template implementation, the array is part of the object itself.

---

## 11. Embedded systems and concurrency

A circular buffer is not automatically thread-safe just because it uses separate `head` and `tail` indices.

Consider an ISR producing UART bytes while a task consumes them.

Potential issues include:

- Both contexts accessing shared state.
- Non-atomic updates or read-modify-write operations.
- Compiler or CPU reordering.
- Incorrect assumptions about atomicity of index types on the target MCU.
- Overflow when the producer is faster than the consumer.

A common design is **SPSC (single-producer, single-consumer)**:

- Exactly one producer updates the write index.
- Exactly one consumer updates the read index.
- The producer and consumer use suitable atomic operations or platform-specific synchronization.
- The design defines what happens when the buffer becomes full.

For ISR-to-task communication, select synchronization primitives appropriate to the MCU, compiler, and RTOS. Depending on the system, this may involve lock-free atomics, short interrupt-masked critical sections, or an RTOS queue.

Do not assume that adding `volatile` makes a buffer thread-safe. `volatile` does not provide atomicity or inter-thread synchronization.

### Full-buffer policies

When a buffer is full, common policies include:

1. **Reject the new item:** `push()` returns `false`.
2. **Overwrite the oldest item:** discard an unread item and advance the read position.
3. **Block the producer:** wait until the consumer frees space, if blocking is safe and appropriate.

For example, silently overwriting unread UART bytes may corrupt a command or protocol frame. The correct policy depends on the application.

---

## 12. Interview questions to practise

1. What is a circular buffer, and why is it useful in embedded systems?
2. What do `head` and `tail` represent?
3. Why do we use modulo when advancing an index?
4. How can you distinguish full and empty states?
5. Why does a head-tail-only implementation sacrifice one slot?
6. How can you use all slots without a count variable?
7. What should happen when a circular buffer is full?
8. What is the time complexity of push and pop?
9. Is a circular buffer automatically thread-safe?
10. How would you design a UART receive ring buffer shared between an ISR and a task?
11. What is the difference between `T`, `T&`, and `const T&` as function parameters?
12. Why is a class useful for implementing a circular buffer?
13. How can templates eliminate duplicate implementations?
14. Why does `volatile` alone not make a circular buffer thread-safe?
15. What constraints does a fixed-array template implementation place on its element type?

---

## 13. Practical exercises

Implement these in order, preferably without looking at the reference implementation:

| Level | Exercise | Concepts practised |
|---|---|---|
| 1 | Integer circular buffer using a class | Encapsulation, indexing |
| 2 | Character circular buffer | Byte buffering |
| 3 | Structure circular buffer | Structs, references |
| 4 | Head-tail-only implementation | Full/empty ambiguity |
| 5 | Overwrite-oldest policy | Buffer management |
| 6 | Generic template implementation | Templates |
| 7 | SPSC producer-consumer buffer | Concurrency |
| 8 | UART receive ring buffer | Embedded application design |

### Suggested self-check

For every implementation, test:

- Pop from an empty buffer.
- Push until full.
- Attempt one extra push.
- Pop one item and push another to verify wraparound.
- Fill, drain, and refill the buffer.
- Confirm that values are returned in FIFO order.
- Verify the chosen overflow policy.

---

## 14. Essential takeaways

1. `head` is the next insertion position.
2. `tail` is the next removal position.
3. Push writes at `head`; pop reads at `tail`.
4. `(index + 1) % SIZE` wraps an index to the beginning.
5. `count` allows all slots to be used and distinguishes full from empty.
6. Using only `head` and `tail` requires reserving one slot.
7. A `full` flag is another way to use all slots without a count.
8. A C++ class encapsulates buffer state and operations.
9. `const T&` is useful for read-only input parameters without copying at function entry.
10. Templates let one implementation support integers, characters, and structures.
11. A circular buffer is not automatically safe for concurrent ISR/task access.

### Core formula

```cpp
nextIndex = (currentIndex + 1) % SIZE;
```

### Recommended learning progression

First implement the three separate classes yourself. Then implement the head-tail-only design. Finally, refactor the three classes into one class template. This helps build understanding of the algorithm, C++ encapsulation, const correctness, and templates.
