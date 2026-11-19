# Array-to-Pointer Decay in C and C++

## 1. The core idea

In most expressions, an array expression is implicitly converted
(decays) to a pointer to its first element.

``` cpp
const char name[] = "J. P. Briggs";
const char* ptrToName = name;
```

-   `name` is declared as an array of 13 `const char` elements.
-   The string has 12 visible characters plus the terminating `'\0'`.
-   In the initializer, `name` undergoes array-to-pointer conversion.
-   The resulting pointer points to `name[0]`.

This is conceptually equivalent to:

``` cpp
const char* ptrToName = &name[0];
```

The array itself is not converted into a pointer object. The
*expression* `name` is converted in this context. The original array
remains an array.

### Visual model

``` text
name:
+---+---+---+---+---+---+---+---+---+---+---+---+----+
| J | . |   | P | . |   | B | r | i | g | g | s | \0 |
+---+---+---+---+---+---+---+---+---+---+---+---+----+
  ^
  |
ptrToName stores the address of name[0]
```

## 2. Array type versus pointer type

These are different types:

  Expression                  Type
  --------------------------- ----------------------
  Declared object `name`      `const char[13]`
  `name` in a decay context   `const char*`
  `&name[0]`                  `const char*`
  `ptrToName`                 `const char*`
  `&name`                     `const char (*)[13]`

The last two expressions are especially important:

``` cpp
&name[0]  // pointer to the first character
&name     // pointer to the entire array
```

They refer to the same starting location, but have different types and
pointer-arithmetic behavior.

``` cpp
uint8_t buffer[16];

uint8_t* p1 = buffer;
uint8_t (*p2)[16] = &buffer;

p1 + 1; // advances by sizeof(uint8_t), normally 1 byte
p2 + 1; // advances by sizeof(uint8_t[16]), normally 16 bytes
```

Pointer arithmetic advances by the size of the pointed-to type.

## 3. `const` in the example

``` cpp
const char name[] = "J. P. Briggs";
const char* ptr = name;
```

-   `const char name[]`: the array elements cannot be modified through
    `name`.
-   `const char* ptr`: pointer to const characters; the characters
    cannot be modified through `ptr`.
-   `ptr` itself can be changed to point somewhere else.

``` cpp
ptr[0] = 'A';       // ERROR: modifies a const character
ptr = "Another";    // OK: changes the pointer value
```

Compare:

``` cpp
char* p;              // pointer to modifiable char
const char* p;        // pointer to const char
char* const p = ...;  // const pointer to modifiable char
const char* const p = ...; // const pointer to const char
```

A string literal cannot be modified. In C++, assigning a string literal
to `char*` is ill-formed:

``` cpp
char* message = "HELLO";       // ERROR in C++
const char* message = "HELLO"; // OK
```

## 4. When does array-to-pointer decay happen?

It happens in many ordinary expressions, including:

``` cpp
int values[10];

int* p = values;       // decay
consume(values);       // decay if consume expects a pointer
values[2];             // indexing uses pointer-like behavior after conversion
```

But there are important contexts where the array type is preserved.

### `sizeof`

``` cpp
uint32_t samples[10];

sizeof(samples); // size of the complete array: 10 * sizeof(uint32_t)
```

The array does not decay in this `sizeof` expression.

### `decltype`

``` cpp
int values[10];

decltype(values) other; // other is int[10], not int*
```

`decltype` preserves the declared type when its operand is an
unparenthesized id-expression.

### Address-of

``` cpp
int values[10];

int* p = values;          // decay to pointer to first element
int (*whole)[10] = &values; // pointer to the whole array
```

### Reference binding

A reference to an array preserves its array type:

``` cpp
int values[10];
int (&ref)[10] = values;
```

## 5. Function parameters: the array-size trap

In a function parameter declaration, an array parameter is adjusted to a
pointer parameter.

These declarations are equivalent:

``` cpp
void process(uint8_t data[]);
void process(uint8_t data[128]);
void process(uint8_t* data);
```

The function receives a pointer, not a complete array. The `128` in the
parameter declaration does **not** make the function receive or know the
array's size.

Therefore:

``` cpp
void process(uint8_t data[])
{
    size_t n = sizeof(data); // WRONG for determining array length
}
```

`sizeof(data)` is the size of a pointer in this function.

Use an explicit length:

``` cpp
void process(const uint8_t* data, size_t length)
{
    for (size_t i = 0; i < length; ++i)
    {
        // process data[i]
    }
}

uint8_t rx_buffer[128];
process(rx_buffer, sizeof(rx_buffer));
```

Rule: when an API takes a raw pointer, pass the length separately unless
the length is otherwise guaranteed by the interface.

## 6. Embedded software applications

### A. UART receive buffers

``` cpp
uint8_t uart_rx_buffer[128];

void process_uart_data()
{
    process_packet(uart_rx_buffer, sizeof(uart_rx_buffer));
}

void process_packet(const uint8_t* data, size_t length)
{
    // Parse only within [data, data + length)
}
```

`uart_rx_buffer` decays to a pointer to its first byte. The size is
passed separately.

### B. SPI and I2C transfers

``` cpp
uint8_t tx_data[] = {0xAA, 0xBB, 0xCC, 0xDD};

spi_transmit(tx_data, sizeof(tx_data));
```

A typical driver API needs: - The address of the first byte. - The
number of bytes to transfer.

### C. DMA transfers

``` cpp
uint8_t dma_buffer[256];

HAL_UART_Receive_DMA(&huart1, dma_buffer, sizeof(dma_buffer));
```

The array expression decays to a pointer for the API call. However,
decay only supplies an address. It does **not** guarantee DMA
suitability.

Also verify: - The buffer remains alive for the entire DMA operation. -
The DMA controller can access the buffer's memory region. - Alignment
requirements are satisfied. - Cache maintenance/coherency is handled on
cache-equipped MCUs. - Ownership and concurrent CPU/DMA access are
correctly managed.

### D. Multidimensional arrays and lookup tables

``` cpp
uint8_t lookup[4][8];

void process(uint8_t table[][8])
{
    table[0][0] = 10;
}
```

The parameter is adjusted to a pointer to an array of 8 bytes:

``` cpp
void process(uint8_t (*table)[8]);
```

It is **not** a `uint8_t**`.

A 2D built-in array is contiguous storage arranged as arrays of rows. A
`T**` normally represents a pointer to a `T*` (often an array of row
pointers), which is a different memory layout.

Useful for display buffers, image data, fixed-size tables, and packet
fields arranged in rows.

## 7. Preventing decay and preserving the array size

### A. Reference-to-array template

``` cpp
template <typename T, size_t N>
void process(T (&data)[N])
{
    // N is the number of array elements
}

uint8_t buffer[128];
process(buffer); // T = uint8_t, N = 128
```

Because the parameter is a reference to an array, the array does not
decay. The compiler deduces the extent `N`.

A reusable clearing function:

``` cpp
template <typename T, size_t N>
void clear_buffer(T (&buffer)[N])
{
    for (size_t i = 0; i < N; ++i)
    {
        buffer[i] = T{};
    }
}
```

Compare:

  Parameter        Effect
  ---------------- ------------------------------------
  `T* data`        pointer; extent not carried
  `T data[]`       adjusted to `T*`
  `T (&data)[N]`   reference to array; extent deduced

### B. `std::array`

``` cpp
#include <array>

std::array<uint8_t, 128> rx_buffer{};

void process(std::array<uint8_t, 128>& buffer);
```

`std::array` is a class type, not a built-in array. It does not undergo
built-in array-to-pointer decay merely by being passed to a function. It
provides `.size()`, iterators, and contiguous storage.

### C. `std::span` (C++20)

``` cpp
#include <span>
#include <cstdint>

void process(std::span<const uint8_t> bytes)
{
    for (uint8_t byte : bytes)
    {
        // process byte
    }
}

uint8_t rx_buffer[128];
process(rx_buffer);
```

`std::span` is a non-owning view of contiguous elements. It carries a
pointer and an extent, making it useful for parsers and
buffer-processing APIs.

Important: `std::span` does not own the memory. The original buffer must
remain alive while the span is used. Also check the compiler,
standard-library, and embedded-platform support before adopting it.

## 8. Common mistakes and interview traps

1.  **Assuming arrays and pointers are the same type.** They are not.
    Decay is a conversion in certain expressions.
2.  **Using `sizeof` on a function parameter declared as `T arr[]`.**
    Inside the function it is a pointer parameter.
3.  **Assuming the compiler passes array length automatically.** Raw
    pointer APIs do not carry the original array extent.
4.  **Confusing `T*` with `T (*)[N]`.** One points to an element; the
    other points to an entire array.
5.  **Treating a 2D array as `T**`.** Their layouts and types differ.
6.  **Assuming decay makes a buffer safe for DMA.** It does not address
    lifetime, alignment, accessibility, or cache coherency.
7.  **Modifying string literals.** Use `const char*` to refer to their
    characters.
8.  **Returning a pointer to a local array.** The local array's lifetime
    ends when the function returns; the pointer then dangles.

## 9. Quick revision table

  Expression / declaration   Key result
  -------------------------- ----------------------------------------
  `int a[10]; int* p = a;`   `a` decays to pointer to first element
  `sizeof(a)`                size of all 10 elements
  `sizeof(p)`                size of pointer
  `&a[0]`                    pointer to first element
  `&a`                       pointer to entire array
  `void f(int a[])`          parameter adjusted to `int*`
  `int (&r)[10] = a`         reference to whole array
  `T (&a)[N]`                template can deduce array extent
  `std::array<T, N>`         fixed-size array wrapper
  `std::span<T>`             non-owning pointer-plus-extent view

## 10. Practice questions

Try answering before checking the explanations.

### Q1. What is the type of `p`?

``` cpp
int data[12];
auto p = data;
```

**Answer:** `int*`. The initializer expression `data` decays to a
pointer to its first element.

### Q2. What does this print on a typical system with 4-byte `int` and 8-byte pointers?

``` cpp
int data[12];
int* p = data;

std::cout << sizeof(data) << '\n';
std::cout << sizeof(p) << '\n';
```

**Answer:** `48` and `8`, respectively. The array size is 12 × 4 bytes;
the pointer size is 8 bytes on the assumed system.

### Q3. Why is this wrong for finding the array length?

``` cpp
void f(int data[])
{
    auto n = sizeof(data);
}
```

**Answer:** The parameter is adjusted to `int*`; `sizeof(data)` is the
pointer size, not the original array size.

### Q4. What is the difference?

``` cpp
int a[8];
int* p = a;
int (*q)[8] = &a;
```

**Answer:** `p` points to an `int`; `q` points to an array of 8 `int`s.
Incrementing `p` advances one element; incrementing `q` advances one
whole row-sized array.

### Q5. Why is `uint8_t**` not a general replacement for `uint8_t (*)[8]`?

**Answer:** A pointer to an array of 8 bytes describes contiguous rows
with a known row extent. A pointer-to-pointer describes a different
level of indirection and commonly points to pointer elements. Their
memory layouts are not interchangeable.

### Q6. Does this guarantee the buffer is DMA-safe?

``` cpp
uint8_t buffer[256];
start_dma(buffer, sizeof(buffer));
```

**Answer:** No. It passes an address and a length. DMA accessibility,
lifetime, alignment, cache coherency, and ownership must still be
validated.

## 11. Suggested hands-on exercise: UART buffer API comparison

In a small firmware or QEMU-hosted C++ exercise, implement the same
operation---counting bytes or parsing a simple frame---using three
interfaces:

1.  `process(const uint8_t* data, size_t length)`
2.  `template <typename T, size_t N> process(T (&data)[N])`
3.  `process(std::span<const uint8_t> data)` (C++20)

Compare: - Can the function determine the extent? - Can it accept a
dynamically sized buffer? - Does it own the memory? - What happens if
the buffer lifetime ends? - Which interface is easiest to use safely in
a driver or packet parser?

## Final mental model

**An array is an object containing elements. A pointer is an object
containing an address. Array-to-pointer decay is an implicit conversion
that gives you a pointer to the first element; it does not turn the
array into a pointer or carry its length along.**

For embedded development, remember:

-   Pass pointer + length for raw-buffer APIs.
-   Preserve extents with array references, `std::array`, or `std::span`
    when appropriate.
-   Treat DMA constraints as separate from C++ pointer conversions.
