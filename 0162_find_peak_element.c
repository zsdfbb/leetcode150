/*
LeetCode 162. 寻找峰值 (Find Peak Element)

题目描述：
峰值元素是指其值严格大于左右相邻值的元素。给你一个整数数组 nums，找到峰值元素并返回其索引。
数组可能包含多个峰值，返回任何一个峰值所在位置即可。

示例：
输入：nums = [1,2,3,1]
输出：2
*/
#include <stdio.h>
#include <stdlib.h>

int findPeakElement(int* nums, int numsSize) {
    int left = 0, right = numsSize - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] < nums[mid + 1]) {
            left = mid + 1; /* 上坡, 峰值在右边 */
        } else {
            right = mid;    /* 下坡, 峰值在 left..mid */
        }
    }
    return left;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int a1[] = {1, 2, 3, 1};
    CHECK(findPeakElement(a1, 4) == 2);
    printf("✓ 测试1通过: [1,2,3,1] -> 2\n");

    int a2[] = {1, 2, 1, 3, 5, 6, 4};
    int r = findPeakElement(a2, 7);
    CHECK(r == 1 || r == 5);
    printf("✓ 测试2通过: [1,2,1,3,5,6,4] -> %d (允许 1 或 5)\n", r);

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
二分查找。如果 nums[mid] < nums[mid+1]，峰值在右边；否则在左边。

图示：

    nums = [1, 2, 3, 1]

    ┌─────────────────────────────────────────┐
    │  left=0, right=3, mid=1               │
    │  nums[1]=2 < nums[2]=3                │
    │  → left=mid+1=2                       │
    │                                          │
    │  left=2, right=3, mid=2               │
    │  nums[2]=3 > nums[3]=1                │
    │  → right=mid=2                        │
    │                                          │
    │  left=2 == right=2 → 返回2            │
    │  nums[2]=3 是峰值 ✓                   │
    └─────────────────────────────────────────┘

    为什么二分有效？
    ┌─────────────────────────────────────────┐
    │  如果 nums[mid] < nums[mid+1]          │
    │  说明右边一定有峰值（因为右端点是-∞） │
    │                                          │
    │  如果 nums[mid] > nums[mid+1]          │
    │  说明 mid 或左边一定有峰值             │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
*/