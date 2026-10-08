# Implementing `strlen()` in C — Interview Revision

## 1. What does `strlen()` do?

`strlen()` returns the number of characters in a C string **before the null terminator `'\0'`**.

Example:

```c
char str[] = "Hello";
```

Memory:

```text
 H   e   l   l   o   \0
```

Therefore:

```text
strlen("Hello") = 5
```

The `'\0'` is **not counted**.

---

## 2. Core idea

Algorithm:

```text
length = 0

while current character != '\0'
    move to next character
    increment length

return length
```

The key concept is that a C string is terminated by `'\0'`.

---

## 3. Index-based implementation

```c
size_t my_strlen(const char *str)
{
    size_t length = 0;

    while (str[length] != '\0')
    {
        length++;
    }

    return length;
}
```

### Complexity

- Time: **O(n)**
- Space: **O(1)**

---

## 4. Pointer-based implementation

Instead of:

```c
str[length]
```

we can use:

```c
*tmp
```

Implementation:

```c
size_t my_strlen(const char *str)
{
    const char *tmp = str;
    size_t length = 0;

    while (*tmp != '\0')
    {
        tmp++;
        length++;
    }

    return length;
}
```

### Pointer movement

For `"Hello"`:

```text
str
 ↓
 H   e   l   l   o   \0
 ↑
tmp
```

Each iteration:

```c
tmp++;
length++;
```

Eventually:

```text
str
 ↓
 H   e   l   l   o   \0
                     ↑
                    tmp

length = 5
```

---

## 5. Pointer-difference version

We don't actually need a separate `length` variable.

```c
size_t my_strlen(const char *str)
{
    const char *tmp = str;

    while (*tmp != '\0')
    {
        tmp++;
    }

    return (size_t)(tmp - str);
}
```

### Why does `tmp - str` work?

For:

```text
"Hello"
```

after the loop:

```text
tmp = str + 5
```

Therefore:

```text
tmp - str
= (str + 5) - str
= 5
```

This gives the number of characters between the beginning of the string and `'\0'`.

---

## 6. Important pointer concept

Do not confuse:

```c
tmp != NULL
```

with:

```c
*tmp != '\0'
```

### `tmp != NULL`

Checks whether the **pointer itself** is NULL.

```c
tmp != NULL
```

means:

> "Does `tmp` contain a valid non-zero address?"

### `*tmp != '\0'`

Checks the **character pointed to by `tmp`**.

```c
*tmp != '\0'
```

means:

> "Is the current character not the end of the string?"

For `strlen()`, we need the second one.

---

## 7. NULL pointer handling

If we call:

```c
my_strlen(NULL);
```

then this is dangerous:

```c
*tmp
```

because `tmp == NULL`.

A defensive implementation can be:

```c
size_t my_strlen(const char *str)
{
    if (str == NULL)
        return 0;

    const char *tmp = str;

    while (*tmp != '\0')
    {
        tmp++;
    }

    return (size_t)(tmp - str);
}
```

Now:

```c
my_strlen(NULL);       // 0
my_strlen("");         // 0
my_strlen("Hello");    // 5
```

### Important interview nuance

The standard C `strlen()` does **not** define behavior for a NULL pointer.

So:

```c
strlen(NULL);
```

is **undefined behavior**.

Therefore, distinguish between:

**Standard-like implementation:**

```c
size_t my_strlen(const char *str)
{
    const char *tmp = str;

    while (*tmp != '\0')
        tmp++;

    return (size_t)(tmp - str);
}
```

**Defensive/custom implementation:**

```c
size_t my_strlen(const char *str)
{
    if (str == NULL)
        return 0;

    const char *tmp = str;

    while (*tmp != '\0')
        tmp++;

    return (size_t)(tmp - str);
}
```

In an interview, explicitly mention this distinction.

---

## 8. Why `const char *`?

The function only **reads** the string. It doesn't modify it.

Therefore:

```c
const char *str
```

is appropriate.

Also, when creating the temporary pointer, preserve constness:

```c
const char *tmp = str;
```

Avoid:

```c
char *tmp = str;
```

because that discards the `const` qualifier.

---

## 9. Why `size_t`?

String lengths and object sizes in C are conventionally represented using:

```c
size_t
```

Therefore:

```c
size_t my_strlen(const char *str)
```

is the appropriate function signature.

---

## 10. Interview explanation

A concise explanation:

> "`strlen()` traverses a null-terminated C string until it finds `'\0'`. I use a const pointer because the string isn't modified. Each iteration advances the pointer. Once the null terminator is reached, the difference between the ending pointer and the starting pointer gives the string length. The algorithm is O(n) time and O(1) space."

---

## 11. Common mistakes

### Mistake 1 — Checking the pointer instead of the character

Wrong:

```c
while (tmp != NULL)
```

Correct:

```c
while (*tmp != '\0')
```

---

### Mistake 2 — Counting `'\0'`

Wrong:

```c
while (*tmp != '\0')
{
    tmp++;
}

return (tmp - str) + 1;
```

The null terminator should **not** be counted.

Correct:

```c
return (size_t)(tmp - str);
```

---

### Mistake 3 — Losing constness

Wrong:

```c
const char *str;
char *tmp = str;
```

Correct:

```c
const char *tmp = str;
```

---

### Mistake 4 — Dereferencing NULL

This is unsafe:

```c
const char *tmp = NULL;

while (*tmp != '\0')
```

A NULL check is required if your custom implementation promises to handle NULL.

---

## 12. Dry run

Input:

```c
char str[] = "ABC";
```

Memory:

```text
Index:    0     1     2     3
        +-----+-----+-----+-----+
Value:  | 'A' | 'B' | 'C' | '\0'|
        +-----+-----+-----+-----+
          ↑
         tmp
```

Iteration 1:

```text
*tmp = 'A'
tmp++
```

Iteration 2:

```text
*tmp = 'B'
tmp++
```

Iteration 3:

```text
*tmp = 'C'
tmp++
```

Now:

```text
*tmp = '\0'
```

Stop.

Therefore:

```text
tmp - str = 3
```

Result:

```text
3
```

---

## 13. Final version to remember

For an interview, remember this version:

```c
size_t my_strlen(const char *str)
{
    const char *tmp = str;

    while (*tmp != '\0')
    {
        tmp++;
    }

    return (size_t)(tmp - str);
}
```

If the interviewer asks for defensive NULL handling:

```c
size_t my_strlen(const char *str)
{
    if (str == NULL)
        return 0;

    const char *tmp = str;

    while (*tmp != '\0')
    {
        tmp++;
    }

    return (size_t)(tmp - str);
}
```

---

## 14. Senior-level questions to practice

1. Why do we use `'\0'` to terminate a C string?
2. What is the difference between `tmp != NULL` and `*tmp != '\0'`?
3. What happens if `strlen()` receives `NULL`?
4. Why is the parameter `const char *`?
5. Why is the return type `size_t`?
6. Why is `tmp - str` valid?
7. What is the time complexity?
8. What is the space complexity?
9. What happens with an empty string `""`?
10. Can `strlen()` determine the size of the allocated buffer?
11. What happens if a character array has no `'\0'` terminator?
12. How would you implement `strlen()` using array indexing?
13. How would you implement it using recursion?
14. Why shouldn't you use `sizeof(str)` inside the function to find the string length?
15. What is the difference between string length and buffer size?

---

## 15. Key takeaway

The three things to remember are:

```c
*tmp != '\0'     // inspect the current character
tmp++            // move to the next character
tmp - str        // calculate number of characters
```

Think:

```text
Pointer → Read character → Check '\0' → Advance → Repeat
```
