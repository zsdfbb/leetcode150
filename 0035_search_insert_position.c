/*
LeetCode 35. 搜索插入位置 (Search Insert Position)

题目描述：
给定一个排序数组和一个目标值，在数组中找到目标值，并返回其索引。如果目标值不存在于数组中，返回它将会被按顺序插入的位置。

示例：
输入：nums = [1,3,5,6], target = 5
输出：2
*/
#include <stdio.h>
#include <stdlib.h>

int searchInsert(int* nums, int numsSize, int target) {
    int left = 0, right = numsSize - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) {
            return mid;
        } else if (nums[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return left;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {1, 3, 5, 6};
    CHECK(searchInsert(n1, 4, 5) == 2);
    printf("✓ 测试1通过\n");

    CHECK(searchInsert(n1, 4, 2) == 1);
    printf("✓ 测试2通过\n");

    CHECK(searchInsert(n1, 4, 7) == 4);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
标准二分查找，找不到时返回应该插入的位置。

图示：

    nums = [1, 3, 5, 6], target = 2

    ┌─────────────────────────────────────────┐
    │  left=0, right=3, mid=1               │
    │  nums[1]=3 > 2 → right=0              │
    │                                          │
    │  left=0, right=0, mid=0               │
    │  nums[0]=1 < 2 → left=1              │
    │                                          │
    │  left=1 > right=0 → 结束              │
    │  返回 left=1                           │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
*/