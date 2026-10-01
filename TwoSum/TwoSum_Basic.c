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

struct Pair
{
    int value;
    int index;
};

int find(struct Pair seen[], int count, int needed)
{
    int i = 0;

    for(i = 0; i < count; i++)
    {
        if(seen[i].value == needed)
            return seen[i].index;
    }

    return -1;
}

void twoSum(int nums[], int size, int target)
{
    struct Pair seen[100];

    int count = 0;
    int index;

    for (int i = 0; i < size; i++)
    {
        int needed = target - nums[i];

        index = find(seen, count, needed);

        if (index != -1)
        {
            printf("Indices: %d, %d\n", index, i);
            return;
        }

        seen[count].index = i;
        seen[count].value = nums[i];

        count++;
    }

    printf("No pair found\n");
}

int main(void)
{
    int nums[] = {2, 7, 11, 15};
    int size = sizeof(nums) / sizeof(nums[0]);
    int target = 26;

    twoSum(nums, size, target);

    return 0;
}

// Time complexity = O(n2)
