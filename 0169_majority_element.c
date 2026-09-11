/*
LeetCode 169. 多数元素 (Majority Element)

题目描述：
给定一个大小为 n 的数组 nums，返回其中的多数元素。
多数元素是指在数组中出现次数大于 ⌊n/2⌋ 的元素。
你可以假设数组是非空的，且给定的数组总是存在多数元素。

示例：
输入：nums = [2,2,1,1,1,2,2]
输出：2
*/
#include <stdio.h>
#include <stdlib.h>

int majorityElement(int* nums, int numsSize) {
    /* 摩尔投票法: 不同的元素互相抵消 */
    int candidate = nums[0];
    int count = 0;

    for (int i = 0; i < numsSize; i++) {
        if (count == 0) candidate = nums[i];
        count += (nums[i] == candidate) ? 1 : -1;
    }
    return candidate;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int a1[] = {2, 2, 1, 1, 1, 2, 2};
    CHECK(majorityElement(a1, 7) == 2);
    printf("✓ 测试1通过: [2,2,1,1,1,2,2] -> 2\n");

    int a2[] = {3, 2, 3};
    CHECK(majorityElement(a2, 3) == 3);
    printf("✓ 测试2通过: [3,2,3] -> 3\n");

    int a3[] = {1};
    CHECK(majorityElement(a3, 1) == 1);
    printf("✓ 测试3通过: [1] -> 1\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
摩尔投票法 - 不同的元素互相抵消，最后剩下的就是多数元素。

图示：

    nums = [2, 2, 1, 1, 1, 2, 2]

    步骤1: candidate=2, count=1
    ┌──────────────────────────────┐
    │  2  2  1  1  1  2  2       │
    │  ^                          │
    │  candidate=2, count=1       │
    └──────────────────────────────┘

    步骤2: num=2 == candidate
    ┌──────────────────────────────┐
    │  2  2  1  1  1  2  2       │
    │     ^                       │
    │  candidate=2, count=2       │
    └──────────────────────────────┘

    步骤3: num=1 != candidate
    ┌──────────────────────────────┐
    │  2  2  1  1  1  2  2       │
    │        ^                    │
    │  candidate=2, count=1       │
    └──────────────────────────────┘

    步骤4: num=1 != candidate
    ┌──────────────────────────────┐
    │  2  2  1  1  1  2  2       │
    │           ^                 │
    │  candidate=2, count=0       │
    └──────────────────────────────┘

    步骤5: count=0, 重新选择 candidate=1
    ┌──────────────────────────────┐
    │  2  2  1  1  1  2  2       │
    │              ^              │
    │  candidate=1, count=1       │
    └──────────────────────────────┘

    步骤6-7: 继续投票...

    最终: candidate=2 (多数元素)

    原理：
    - 多数元素出现次数 > n/2
    - 即使与其他所有元素抵消，它仍然会剩余
    - 所以最后剩下的 candidate 一定是多数元素

时间复杂度：O(n)
空间复杂度：O(1)
*/