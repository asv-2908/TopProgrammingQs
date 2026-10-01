/*
You are given an array of integers nums and an integer target, return indices of the two numbers such that they add up to target.

You may assume that each input would have exactly one solution, and you may not use the same element twice.

You can return the answer in any order.

 

Example 1:

Input: nums = [2,7,11,15], target = 9
Output: [0,1]
Explanation: Because nums[0] + nums[1] == 9, we return [0, 1].
Example 2:

Input: nums = [3,2,4], target = 6
Output: [1,2]
Example 3:

Input: nums = [3,3], target = 6
Output: [0,1]
 

Constraints:

2 <= nums.length <= 104
-109 <= nums[i] <= 109
-109 <= target <= 109
Only one valid answer exists.
 

Follow-up: Can you come up with an algorithm that is less than O(n2) time complexity?

Flow to remember:
-------------------

nums[i]
   ↓
needed = target - nums[i]
   ↓
find(needed in seen)
   ↓
 ┌───────────────┐
 │ Found?        │
 └───────────────┘
    ↓         ↓
   YES        NO
    ↓          ↓
return      store
indices     value + original index

*/

#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 100

struct HashNode
{
    int value;
    int index;
    struct HashNode *next;
};

struct HashNode *table[TABLE_SIZE];

int hash(int value)
{
    int index = value % TABLE_SIZE;

    if (index < 0)
    {
        index += TABLE_SIZE;
    }

    return index;
}

void insert(struct HashNode *table[], int value, int index)
{
    int bucket = hash(value);

    struct HashNode *myNode = malloc(sizeof(struct HashNode));
    myNode->value = value;
    myNode->index = index;
    myNode->next = table[bucket];
    
    table[bucket] = myNode;
}

int find(struct HashNode *table[], int needed)
{
    int bucket = hash(needed);
    struct HashNode *temp = table[bucket];
    while(temp != NULL)
    {
        if(temp->value == needed)
            return temp->index;
        temp = temp->next;
    }
    return -1;
}

int* twoSum(int* nums, int numsSize, int target, int* returnSize)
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

            result[0] = index;
            result[1] = i;

            *returnSize = 2;

            return result;
        }

        insert(table, nums[i], i);
    }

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

/*
for each element          O(n)
    hash()                O(1)
    find() average        O(1)
    insert()              O(1)

Total = O(n) average
*/
