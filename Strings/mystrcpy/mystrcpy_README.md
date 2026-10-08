# Implementing `strcpy()` in C — Interview Revision

## 1. What does `strcpy()` do?

`strcpy()` copies a C string from a source buffer to a destination buffer.

It copies **all characters including the terminating `'\0'`**.

### Prototype

```c
char *strcpy(char *dest, const char *src);
```

- `dest` → destination buffer
- `src` → source string
- `const` on `src` → source should not be modified
- Return value → pointer to the beginning of `dest`

---

## 2. Core idea

Given:

```c
char src[] = "Hello";
char dest[10];
```

Memory conceptually looks like:

```text
src:  H  e  l  l  o  \0
      ↓  ↓  ↓  ↓  ↓  ↓
dest: H  e  l  l  o  \0
```

The algorithm is:

1. Read a character from `src`
2. Copy it to `dest`
3. Move both pointers forward
4. Stop **after copying `'\0'`**
5. Return the original destination pointer

---

## 3. Simple implementation — recommended for learning

```c
char *my_strcpy(char *dest, const char *src)
{
    char *original_dest = dest;

    while (*src != '\0')
    {
        *dest = *src;
        dest++;
        src++;
    }

    *dest = '\0';

    return original_dest;
}
```

### Why this works

The loop checks the **source**:

```c
while (*src != '\0')
```

because the source tells us when the string has ended.

After copying all normal characters, we explicitly copy:

```c
*dest = '\0';
```

This ensures the destination is a valid C string.

Finally:

```c
return original_dest;
```

returns the beginning of the destination.

---

## 4. Important mistake: checking destination

This is **wrong**:

```c
while (*dest != '\0')
{
    *dest = *src;
    dest++;
    src++;
}
```

### Why?

The destination may contain uninitialized data before copying:

```text
dest → ? ? ? ? ? ?
src  → H e l l o \0
```

Therefore, `*dest` cannot reliably tell us when the source string ends.

### Interview rule

> **The source determines when copying stops. The destination receives the data.**

---

## 5. Important mistake: forgetting `'\0'`

This is incomplete:

```c
while (*src != '\0')
{
    *dest = *src;
    dest++;
    src++;
}

return original_dest;
```

The problem is that the terminating `'\0'` was never copied.

Result:

```text
src:  H  e  l  l  o  \0

dest: H  e  l  l  o  ?
```

The destination is not guaranteed to be a valid C string.

Correct:

```c
*dest = '\0';
```

---

## 6. Important mistake: returning the advanced pointer

Consider:

```c
char *original_dest = dest;

while (*src != '\0')
{
    *dest = *src;
    dest++;
    src++;
}

return dest;   // WRONG
```

After copying `"Hello"`:

```text
original_dest
     ↓
dest → H e l l o \0
               ↑
             dest
```

`dest` has moved to the end.

`strcpy()` should return the **beginning** of the destination:

```c
return original_dest;
```

---

## 7. Compact pointer version

Once the simple version is clear, you can write:

```c
char *my_strcpy(char *dest, const char *src)
{
    char *original_dest = dest;

    while ((*dest++ = *src++) != '\0')
    {
    }

    return original_dest;
}
```

### What happens here?

This single expression:

```c
*dest++ = *src++
```

does three things:

1. Reads the character from `src`
2. Copies it to `dest`
3. Advances both pointers

The condition checks the value that was copied:

```c
(*dest++ = *src++) != '\0'
```

When the copied character is `'\0'`, the loop stops.

---

## 8. Pointer increment understanding

Be comfortable with:

```c
*dest++
```

It means:

```c
*(dest++)
```

not:

```c
(*dest)++
```

So:

```c
*dest++ = *src++;
```

means:

```text
copy *src to *dest
then increment src
then increment dest
```

---

## 9. Full test program

```c
#include <stdio.h>

char *my_strcpy(char *dest, const char *src)
{
    char *original_dest = dest;

    while (*src != '\0')
    {
        *dest = *src;
        dest++;
        src++;
    }

    *dest = '\0';

    return original_dest;
}

int main(void)
{
    char src[] = "Hello";
    char dest[20];

    my_strcpy(dest, src);

    printf("Source      : %s\n", src);
    printf("Destination : %s\n", dest);

    return 0;
}
```

Expected output:

```text
Source      : Hello
Destination : Hello
```

---

## 10. Trace example

For:

```c
src = "Cat";
```

### Initial state

```text
src  → C a t \0
dest → ? ? ? ?
```

### Iteration 1

```text
dest[0] = src[0]
```

```text
C ? ? ?
```

### Iteration 2

```text
dest[1] = src[1]
```

```text
C a ? ?
```

### Iteration 3

```text
dest[2] = src[2]
```

```text
C a t ?
```

### Final step

```text
dest[3] = '\0'
```

Result:

```text
C a t \0
```

---

## 11. Complexity

For a source string of length `n`:

### Time

```text
O(n)
```

Every character must be copied.

### Extra space

```text
O(1)
```

Only pointer variables are used.

---

## 12. Interview questions to practice

### Q1. Why is `src` declared as `const`?

Because `strcpy()` should read from the source without modifying it.

### Q2. Why must `'\0'` be copied?

Because C strings are terminated by `'\0'`. Without it, functions such as `printf("%s")` cannot know where the string ends.

### Q3. Why can't we use `while (*dest != '\0')`?

Because the destination may contain uninitialized or unrelated data before copying.

### Q4. Why do we save `original_dest`?

Because the destination pointer is advanced during copying. We need the original address for the return value.

### Q5. What does this do?

```c
while ((*dest++ = *src++) != '\0')
```

It copies each character, advances both pointers, and stops after copying the terminating `'\0'`.

### Q6. What happens if `dest` is too small?

`strcpy()` does not know the destination size. It can write beyond the destination buffer, causing **buffer overflow / undefined behavior**.

---

## 13. Important safety point

`strcpy()` assumes that `dest` has enough space for:

```text
source characters + '\0'
```

For example:

```c
char src[] = "Hello";   // 6 bytes including '\0'
char dest[5];           // TOO SMALL
```

This is unsafe:

```c
strcpy(dest, src);
```

because `dest` needs at least 6 bytes.

---

## 14. Key takeaway

Remember these four rules:

```text
1. Read from src
2. Write to dest
3. Copy the terminating '\0'
4. Return the original dest pointer
```

### Best learning implementation

```c
char *my_strcpy(char *dest, const char *src)
{
    char *original_dest = dest;

    while (*src != '\0')
    {
        *dest = *src;
        dest++;
        src++;
    }

    *dest = '\0';

    return original_dest;
}
```

### Compact interview implementation

```c
char *my_strcpy(char *dest, const char *src)
{
    char *original_dest = dest;

    while ((*dest++ = *src++) != '\0')
        ;

    return original_dest;
}
```

---

## 15. Before moving to `strncpy()`

Make sure you can explain without looking:

```c
while (*src != '\0')
{
    *dest = *src;
    dest++;
    src++;
}

*dest = '\0';
```

And answer:

> **Why do we check `src`, not `dest`, and why must `'\0'` be copied?**
