/*
LeetCode 34. 在排序数组中查找元素的第一个和最后一个位置 (Find First and Last Position of Element in Sorted Array)

题目描述：
给你一个按照非递减顺序排列的整数数组 nums，和一个目标值 target。请你找出给定目标值在数组中的开始位置和结束位置。

示例：
输入：nums = [5,7,7,8,8,10], target = 8
输出：[3,4]
*/
#include <stdio.h>
#include <stdlib.h>

static int find_left(int *nums, int n, int target) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return left;
}

static int find_right(int *nums, int n, int target) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] <= target) left = mid + 1;
        else right = mid - 1;
    }
    return right;
}

int* searchRange(int* nums, int numsSize, int target, int* returnSize) {
    int *res = malloc(2 * sizeof(int));
    *returnSize = 2;

    if (numsSize == 0) {
        res[0] = -1;
        res[1] = -1;
        return res;
    }

    int left = find_left(nums, numsSize, target);
    int right = find_right(nums, numsSize, target);

    if (left <= right) {
        res[0] = left;
        res[1] = right;
    } else {
        res[0] = -1;
        res[1] = -1;
    }
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

int main(void) {
    int size;

    int n1[] = {5, 7, 7, 8, 8, 10};
    int *r = searchRange(n1, 6, 8, &size);
    CHECK(size == 2 && eq(r, (int[]){3, 4}, 2));
    free(r);
    printf("✓ 测试1通过\n");

    r = searchRange(n1, 6, 6, &size);
    CHECK(eq(r, (int[]){-1, -1}, 2));
    free(r);
    printf("✓ 测试2通过\n");

    r = searchRange(n1, 0, 0, &size);
    CHECK(eq(r, (int[]){-1, -1}, 2));
    free(r);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
两次二分查找，分别找左边界和右边界。

图示：

    nums = [5, 7, 7, 8, 8, 10], target = 8

    ┌─────────────────────────────────────────┐
    │  找左边界（第一个8）：                 │
    │  5  7  7  8  8  10                     │
    │  ↑        ↑                             │
    │  L        M                             │
    │  nums[M]=8 >= target, R=M-1           │
    │                                          │
    │  最终 left=3 (第一个8的位置)           │
    │                                          │
    │  找右边界（最后一个8）：               │
    │  5  7  7  8  8  10                     │
    │           ↑     ↑                       │
    │           L     R                       │
    │  nums[M]=8 <= target, L=M+1           │
    │                                          │
    │  最终 right=4 (最后一个8的位置)        │
    │                                          │
    │  结果: [3, 4]                           │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
*/