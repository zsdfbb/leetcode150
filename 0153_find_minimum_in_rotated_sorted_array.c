/*
LeetCode 153. 寻找旋转排序数组中的最小值 (Find Minimum in Rotated Sorted Array)

题目描述：
已知一个长度为 n 的数组，预先按照升序排列，经由 1 到 n 次旋转后，得到输入数组。
给你一个元素值互不相同的数组 nums，返回其中的最小元素。

示例：
输入：nums = [3,4,5,1,2]
输出：1
*/
#include <stdio.h>
#include <stdlib.h>

int findMin(int* nums, int numsSize) {
    int left = 0, right = numsSize - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] > nums[right]) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return nums[left];
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int a1[] = {3, 4, 5, 1, 2};
    CHECK(findMin(a1, 5) == 1);
    printf("✓ 测试1通过: [3,4,5,1,2] = 1\n");

    int a2[] = {4, 5, 6, 7, 0, 1, 2};
    CHECK(findMin(a2, 7) == 0);
    printf("✓ 测试2通过: [4,5,6,7,0,1,2] = 0\n");

    int a3[] = {11, 13, 15, 17};
    CHECK(findMin(a3, 4) == 11);
    printf("✓ 测试3通过: [11,13,15,17] = 11\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
二分查找。如果 mid 大于 right，说明最小值在右半部分。

图示：

    nums = [3, 4, 5, 1, 2]

    ┌─────────────────────────────────────────┐
    │  left=0, right=4, mid=2               │
    │  nums[2]=5 > nums[4]=2                │
    │  → 最小值在右半: left=3               │
    │                                          │
    │  left=3, right=4, mid=3               │
    │  nums[3]=1 < nums[4]=2                │
    │  → right=3                             │
    │                                          │
    │  left=3 == right=3 → 返回 nums[3]=1   │
    └─────────────────────────────────────────┘

    为什么这样有效？
    ┌─────────────────────────────────────────┐
    │  旋转后数组分成两部分：                 │
    │  [3, 4, 5] [1, 2]                      │
    │  ────────   ────                        │
    │   较大部分   较小部分                   │
    │                                          │
    │  nums[mid] > nums[right] 说明 mid      │
    │  在较大部分，最小值在右边               │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
*/