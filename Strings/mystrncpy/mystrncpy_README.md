# `strncpy()` in C — Interview Revision

## Prototype

```c
char *strncpy(char *dest, const char *src, size_t n);
```

`strncpy()` copies **at most `n` characters** from `src` to `dest`.

- `strcpy()` → copies until `\0`
- `strncpy()` → copies at most `n` characters

---

## Correct implementation

```c
char *my_strncpy(char *dest, const char *src, size_t n)
{
    char *original_dest = dest;

    while (n && *src != '\0')
    {
        *dest++ = *src++;
        n--;
    }

    while (n)
    {
        *dest++ = '\0';
        n--;
    }

    return original_dest;
}
```

## How the two loops work

### First loop

```c
while (n && *src != '\0')
{
    *dest++ = *src++;
    n--;
}
```

Copies while:

1. `n > 0`
2. Source has not reached `\0`

The loop stops when either the source ends or `n` characters have been copied.

### Second loop

```c
while (n)
{
    *dest++ = '\0';
    n--;
}
```

If the source ended before `n` characters were copied, the remaining destination bytes are padded with `\0`.

---

# The most important `strncpy()` behavior

## Case 1: Source is shorter than `n`

```c
char src[] = "Hi";
char dest[5];

strncpy(dest, src, 5);
```

Result:

```text
H i \0 \0 \0
```

`strncpy()` copies the source terminator and pads the remaining bytes with `\0`.

**Rule:**

```text
strlen(src) < n
→ destination is null-terminated
→ remaining bytes are padded with \0
```

---

## Case 2: Source is longer than or equal to `n`

```c
char src[] = "HelloWorld";
char dest[5];

strncpy(dest, src, 5);
```

Result:

```text
H e l l o
```

There is **no `\0`**.

**Rule:**

```text
strlen(src) >= n
→ exactly n characters are copied
→ \0 is NOT appended
```

This is the most important `strncpy()` interview trap.

---

# Why this matters

This is unsafe:

```c
char src[] = "HelloWorld";
char dest[5];

strncpy(dest, src, 5);

printf("%s\n", dest);   // unsafe
```

`printf("%s")` expects a null-terminated C string. Since `dest` has no guaranteed `\0`, reading it as a string can cause undefined behavior.

---

# `strcpy()` vs `strncpy()`

| Feature | `strcpy()` | `strncpy()` |
|---|---|---|
| Size limit | No | Yes, `n` |
| Copies until source `\0` | Yes | Yes |
| Copies at most `n` | No | Yes |
| Pads with `\0` | No | Yes, if source ends early |
| Guarantees null termination | Yes, with valid destination | **No** |
| Main risk | Destination overflow | Missing `\0` when source >= `n` |

---

# Pointer expression

```c
*dest++ = *src++;
```

is effectively:

```c
*dest = *src;
dest++;
src++;
```

It copies one character and advances both pointers.

---

# Why save `original_dest`?

```c
char *original_dest = dest;
```

During copying, `dest` moves forward.

Therefore:

```text
original_dest → beginning of destination
dest           → current/end position
```

So we return:

```c
return original_dest;
```

---

# Example trace

```c
char src[] = "Cat";
char dest[6];

my_strncpy(dest, src, 6);
```

After copying the source:

```text
C a t
```

The source reached `\0` while `n` is still 3.

The second loop produces:

```text
C a t \0 \0 \0
```

---

# Source longer than destination limit

```c
char src[] = "Computer";
char dest[4];

my_strncpy(dest, src, 4);
```

Result:

```text
C o m p
```

`n` becomes zero, so copying stops.

There is **no null terminator**.

---

# Edge case: `n == 0`

```c
my_strncpy(dest, "Hello", 0);
```

Nothing is copied. The destination remains unchanged.

---

# Complexity

```text
Time:  O(n)
Space: O(1)
```

---

# Interview questions

### Q1. Does `strncpy()` always null-terminate?

**No.** If the source length is greater than or equal to `n`, no `\0` is appended.

### Q2. When does `strncpy()` add null bytes?

When the source reaches `\0` before `n` characters have been copied. Remaining bytes are padded with `\0`.

### Q3. Why can `strncpy()` be dangerous?

Because it is commonly assumed to always create a null-terminated string. It does not.

### Q4. Why is the second loop needed?

To pad the destination with `\0` when the source is shorter than `n`.

### Q5. What stops the first loop?

Either:

```text
n == 0
```

or:

```text
*src == '\0'
```

---

# Key rule to memorize

```text
strlen(src) < n
    → \0 is copied
    → remaining bytes are padded with \0

strlen(src) >= n
    → exactly n bytes are copied
    → NO \0 is added
```

> **`strncpy()` does not guarantee null termination.**

---

# Your final implementation

```c
char *my_strncpy(char *dest, const char *src, size_t n)
{
    char *original_dest = dest;

    while (n && *src != '\0')
    {
        *dest++ = *src++;
        n--;
    }

    while (n)
    {
        *dest++ = '\0';
        n--;
    }

    return original_dest;
}
```

