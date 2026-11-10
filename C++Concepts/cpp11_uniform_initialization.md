# C++11 Uniform Initialization — Revision Notes

> **One-line definition:** Uniform initialization uses curly braces `{}` to initialize variables and objects. Introduced in C++11, it provides consistent syntax and rejects many narrowing conversions at compile time.

## 1. The three common initialization forms

```cpp
int a = 10;  // Copy initialization
int b(10);   // Direct initialization
int c{10};   // Direct-list (uniform) initialization
```

All three initialize an `int` to `10`, but they are **not interchangeable in every situation**.

## 2. Main benefit: catches narrowing conversions

A *narrowing conversion* can lose information—for example, converting a floating-point value to an integer.

```cpp
int a = 3.14;  // Usually compiles; a becomes 3
int b(3.14);   // Usually compiles; b becomes 3
int c{3.14};   // ERROR: narrowing conversion
```

More examples:

```cpp
int count{4.0};          // ERROR: double to int
unsigned char code{300}; // ERROR: value is out of range
int valid{42};           // OK
```

**Remember:** braces catch many unsafe conversions, but they do not make every conversion safe or validate application logic.

## 3. Initializing different kinds of objects

```cpp
int count{42};
double temperature{36.5};
char initial{'A'};

int values[]{10, 20, 30};

struct SensorConfig {
    unsigned char address;
    unsigned int sample_rate;
    bool enabled;
};

SensorConfig config{0x48, 1000, true};
```

For aggregates such as this `SensorConfig`, the values initialize members in declaration order.

## 4. The important `{}` versus `()` difference

With standard-library containers, braces can select an `std::initializer_list` constructor.

```cpp
#include <vector>

std::vector<int> a(5, 10);
std::vector<int> b{5, 10};
```

- `a` contains **five elements**, each equal to `10`.
- `b` contains **two elements**: `5` and `10`.

Why? `std::vector<int>` has a constructor taking a count and a value, as well as an initializer-list constructor. When a viable initializer-list constructor is available, list-initialization gives it priority.

**Practical rule:** Use braces when you want list-style initialization and narrowing checks. Check the constructor overloads when `{}` and `()` might mean different things.

## 5. Empty braces: `{}`

```cpp
int a{};          // Value-initialized: 0
bool ready{};     // false
double reading{}; // 0.0
```

For class types, the result depends on the type's constructors and initialization rules. Do not assume empty braces always mean “call the default constructor” in exactly the same way for every type.

## 6. Embedded C++ example

```cpp
#include <cstdint>

struct SensorConfig {
    std::uint8_t i2c_address;
    std::uint16_t sample_rate_hz;
    bool enabled;
};

SensorConfig config{0x48, 1000, true};
```

Benefits:
- Makes initial values visible at the point of construction.
- Helps detect narrowing conversions at compile time.
- Is convenient for aggregate configuration data.

Caution: use appropriate integer widths and verify ranges/semantics for protocol fields and hardware registers. Braces do not replace validation of the configuration itself.

## 7. Quick comparison

| Form | Example | Key point |
|---|---|---|
| Copy initialization | `int x = 10;` | Familiar assignment-like syntax |
| Direct initialization | `int x(10);` | Parentheses initialize directly |
| Direct-list initialization | `int x{10};` | Rejects narrowing; can prefer initializer-list constructors |
| Value initialization | `int x{};` | For this scalar, initializes to zero |

Terminology note: “uniform initialization” is a common informal name. The standard terminology includes **list-initialization**, with **direct-list-initialization** for declarations such as `int x{10};`.

## 8. Interview questions to test yourself

Try answering before opening the solutions.

### Q1. What happens here?

```cpp
int x{10.5};
```

### Q2. What are the contents of these vectors?

```cpp
std::vector<int> a(3, 7);
std::vector<int> b{3, 7};
```

### Q3. What does this initialize `count` to?

```cpp
int count{};
```

### Q4. Why might braces change which constructor is called?

Think about `std::initializer_list` constructors.

<details>
<summary><strong>Show answers</strong></summary>

1. **Compilation error:** `10.5` to `int` is a narrowing conversion in list-initialization.
2. `a` is `{7, 7, 7}`; `b` is `{3, 7}`.
3. `count` becomes `0`.
4. List-initialization gives viable initializer-list constructors priority over other constructors in overload resolution.

</details>

## 9. Final memory hook

**Braces = consistent initialization syntax + narrowing checks + possible initializer-list constructor selection.**

When reviewing code, ask:
1. Could this value be narrowed?
2. Does this type have an initializer-list constructor?
3. Do `{}` and `()` produce different results for this type?
