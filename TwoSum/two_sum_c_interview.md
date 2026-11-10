# Two Sum in C — Interview Explanation

## 1. Problem

Given an integer array `nums` and an integer `target`, find two different indices `i` and `j` such that:

```text
nums[i] + nums[j] = target
```

Example:

```c
nums = {2, 7, 11, 15}
target = 9
```

Answer:

```text
[0, 1]
```

because:

```text
nums[0] + nums[1] = 2 + 7 = 9
```

---

# 2. How I Would Explain My Approach

Start with the brute-force solution.

For every element, check every element after it:

```text
for each i
    for each j > i
        if nums[i] + nums[j] == target
            return i, j
```

This takes:

```text
Time  = O(n²)
Space = O(1)
```

Then optimize.

For every current value:

```text
needed = target - current
```

Instead of scanning the entire previous portion of the array to find `needed`, use a hash table.

The key idea is:

```text
current value
      |
      v
needed = target - current
      |
      v
Have I already seen needed?
      |
   +--+--+
   |     |
  YES    NO
   |     |
return   store current
indices  value + index
```

This gives an average O(1) lookup.

---

# 3. Example Walkthrough

Input:

```c
nums = {2, 7, 11, 15}
target = 9
```

### Iteration 1

```text
i = 0
current = 2

needed = 9 - 2 = 7
```

Search for `7`.

It isn't in the hash table.

Store:

```text
2 -> index 0
```

### Iteration 2

```text
i = 1
current = 7

needed = 9 - 7 = 2
```

Search for `2`.

It is already in the hash table:

```text
2 -> index 0
```

Therefore:

```text
answer = [0, 1]
```

---

# 4. Why a Hash Table?

A linear search gives:

```text
find(needed) = O(n)
```

and because we do it for every element:

```text
O(n) × O(n) = O(n²)
```

A hash table gives approximately:

```text
find(needed) = O(1) average
```

Therefore:

```text
O(n) × O(1) = O(n) average
```

Space complexity:

```text
O(n)
```

because we may store every input value.

---

# 5. Hash Table Design in C

C does not provide a built-in hash map like C++'s `unordered_map`.

We implement one using:

- an array of buckets
- linked lists for collisions

Each node stores:

```c
struct HashNode
{
    int value;
    int index;
    struct HashNode *next;
};
```

Conceptually:

```text
Hash table

bucket 0 -> NULL
bucket 1 -> NULL
bucket 2 -> [12, index 0] -> [22, index 1] -> NULL
bucket 3 -> NULL
...
```

If two values produce the same hash value, they go into the same bucket's linked list.

This technique is called:

**Separate Chaining**

---

# 6. Hash Function

We need to convert a value into a valid bucket index.

```c
int hash(int value)
{
    int bucket = value % TABLE_SIZE;

    if (bucket < 0)
        bucket += TABLE_SIZE;

    return bucket;
}
```

The negative-value handling is important because C's `%` operator can produce a negative remainder.

For example:

```text
value = -7
TABLE_SIZE = 10

-7 % 10 = -7        // C remainder
-7 + 10 = 3         // valid bucket

hash(-7) = 3
```

---

# 7. Insert Operation

To insert a value:

```text
value + original index
        |
        v
   hash(value)
        |
        v
     bucket
        |
        v
create node
        |
        v
insert at beginning of linked list
```

Inserting at the beginning is O(1).

```c
void insert(struct HashNode *table[], int value, int index)
{
    int bucket = hash(value);

    struct HashNode *node = malloc(sizeof(struct HashNode));

    node->value = value;
    node->index = index;

    node->next = table[bucket];
    table[bucket] = node;
}
```

---

# 8. Find Operation

To find a value:

```text
needed
  |
  v
hash(needed)
  |
  v
correct bucket
  |
  v
walk only that bucket's linked list
```

```c
int find(struct HashNode *table[], int needed)
{
    int bucket = hash(needed);

    struct HashNode *node = table[bucket];

    while (node != NULL)
    {
        if (node->value == needed)
            return node->index;

        node = node->next;
    }

    return -1;
}
```

Notice that `find()` returns the **original index in `nums`**, not the position in the hash table.

---

# 9. Why Store the Original Index?

Suppose:

```c
nums = {10, 2, 7, 4}
```

When we insert `7`:

```text
value = 7
original index = 2
```

The hash table stores:

```text
7 -> 2
```

So when `7` is found later, we can return:

```text
2
```

The hash table's bucket position is only an implementation detail.

---

# 10. Complete Two Sum Algorithm

For every element:

```text
1. Calculate:
       needed = target - nums[i]

2. Search hash table for needed.

3. If found:
       return {previous_index, i}

4. Otherwise:
       insert nums[i] with its original index.

5. Continue.
```

Important:

**Search first, insert second.**

This prevents using the same element twice.

For example:

```text
nums = {3}
target = 6
```

We should not use the same `3` twice.

---

# 11. Final C Solution

```c
#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 100003

struct HashNode
{
    int value;
    int index;
    struct HashNode *next;
};

int hash(int value)
{
    int bucket = value % TABLE_SIZE;

    if (bucket < 0)
        bucket += TABLE_SIZE;

    return bucket;
}

void insert(struct HashNode *table[], int value, int index)
{
    int bucket = hash(value);

    struct HashNode *node = malloc(sizeof(struct HashNode));

    if (node == NULL)
        return;

    node->value = value;
    node->index = index;

    node->next = table[bucket];
    table[bucket] = node;
}

int find(struct HashNode *table[], int needed)
{
    int bucket = hash(needed);

    struct HashNode *node = table[bucket];

    while (node != NULL)
    {
        if (node->value == needed)
            return node->index;

        node = node->next;
    }

    return -1;
}

void freeTable(struct HashNode *table[])
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        struct HashNode *node = table[i];

        while (node != NULL)
        {
            struct HashNode *next = node->next;
            free(node);
            node = next;
        }
    }
}

int *twoSum(int *nums, int numsSize, int target, int *returnSize)
{
    struct HashNode *table[TABLE_SIZE] = {NULL};

    *returnSize = 0;

    for (int i = 0; i < numsSize; i++)
    {
        int needed = target - nums[i];

        int index = find(table, needed);

        if (index != -1)
        {
            int *result = malloc(2 * sizeof(int));

            if (result == NULL)
            {
                freeTable(table);
                return NULL;
            }

            result[0] = index;
            result[1] = i;

            *returnSize = 2;

            freeTable(table);

            return result;
        }

        insert(table, nums[i], i);
    }

    freeTable(table);

    return NULL;
}

int main(void)
{
    int nums[] = {2, 7, 11, 15};
    int size = sizeof(nums) / sizeof(nums[0]);
    int target = 26;

    int returnSize = 0;

    int *found = twoSum(nums, size, target, &returnSize);

    if (found != NULL)
    {
        printf("%d, %d\n", found[0], found[1]);
        free(found);
    }
    else
    {
        printf("No pair found\n");
    }

    return 0;
}
```

Output:

```text
2, 3
```

because:

```text
nums[2] + nums[3]
= 11 + 15
= 26
```

---

# 12. Complexity

### Average case

```text
Hash calculation       O(1)
Hash lookup             O(1)
Insertion               O(1)

For n elements:
Time  = O(n) average
Space = O(n)
```

### Worst case

If many values collide into the same bucket, a bucket's linked list can become long.

In the extreme case:

```text
find() = O(n)
```

and the total can degrade to:

```text
O(n²)
```

A good hash function and appropriately sized table keep collisions low in practice.

---

# 13. Interview Explanation — 60 Seconds

A concise interview answer:

> "The brute-force solution checks every pair and takes O(n²) time. To optimize it, for each element I calculate the complementary value as `target - nums[i]`. I maintain a hash table mapping each previously seen value to its original array index. Before inserting the current value, I check whether the complement already exists. If it does, I return the stored index and the current index. Since hash lookup and insertion are O(1) on average, the overall time complexity is O(n) average, with O(n) additional space. Since this is C, I implemented the hash table using an array of buckets and linked lists for collision handling."

---

# 14. Questions the Interviewer May Ask

### Why search before inserting?

To avoid using the same array element twice.

### Why store the index?

Because the problem asks for indices, not just values.

### Why use linked lists?

To handle hash collisions using separate chaining.

### Why insert at the beginning?

It makes insertion O(1); there is no need to traverse the list.

### Why pass `count` in the old solution?

Because arrays decay to pointers when passed to functions, so the function cannot determine the original array length using `sizeof()`.

### Why is the old solution O(n²)?

Because `find()` performed a linear search and was called once for every element.

### What is the average complexity?

```text
O(n) time
O(n) space
```

### What is the worst-case complexity?

```text
O(n²)
```

if all values collide into the same bucket.

### Why use `malloc()` for the result?

The returned array must remain valid after `twoSum()` returns.

### Who frees the result?

The caller:

```c
free(found);
```

### Who frees the hash nodes?

`twoSum()` calls:

```c
freeTable(table);
```

before returning.

---

# 15. Mental Model

Remember this:

```text
                 Two Sum
                    |
                    v
       needed = target - current
                    |
                    v
          ┌─────────────────┐
          │ Hash lookup     │
          │ for needed      │
          └────────┬────────┘
                   |
             ┌─────┴─────┐
             |           |
           FOUND       NOT FOUND
             |           |
             v           v
       return pair    insert current
                         |
                         v
                    next element
```

The key interview sentence:

> **"I trade O(n) extra space for O(1) average lookup, reducing the overall time from O(n²) to O(n)."**

---

# 16. C++ Implementation

C++ provides `std::unordered_map`, so we can store each previously seen value and its index without implementing a hash table ourselves.

```cpp
#include <unordered_map>
#include <vector>

std::vector<int> twoSum(const std::vector<int>& nums, int target)
{
    std::unordered_map<int, int> indexByValue;

    for (int i = 0; i < static_cast<int>(nums.size()); i++)
    {
        int complement = target - nums[i];

        auto it = indexByValue.find(complement);

        if (it != indexByValue.end())
            return {it->second, i};

        indexByValue[nums[i]] = i;
    }

    return {}; // No pair found
}
```

The function checks for the complement before storing the current value, which prevents using the same element twice. It also handles duplicate values, such as `{3, 3}` with a target of `6`.

The returned indices are zero-based. An empty vector indicates that no pair was found.

```text
Average time = O(n)
Extra space  = O(n)
```
