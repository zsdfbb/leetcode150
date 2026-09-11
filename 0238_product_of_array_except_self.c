/*
LeetCode 238. 除自身以外数组的乘积 (Product of Array Except Self)

题目描述：
给你一个整数数组 nums，返回数组 answer，其中 answer[i] 等于 nums 中除 nums[i] 之外其余各元素的乘积。
不能使用除法。

示例：
输入: nums = [1,2,3,4]
输出: [24,12,8,6]
*/
#include <stdio.h>
#include <stdlib.h>

int* productExceptSelf(int* nums, int numsSize, int* returnSize) {
    int *res = malloc((size_t)numsSize * sizeof(int));

    int left = 1;
    for (int i = 0; i < numsSize; i++) {
        res[i] = left;
        left *= nums[i];
    }

    int right = 1;
    for (int i = numsSize - 1; i >= 0; i--) {
        res[i] *= right;
        right *= nums[i];
    }

    *returnSize = numsSize;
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
    int *r;

    int n1[] = {1, 2, 3, 4};
    r = productExceptSelf(n1, 4, &size);
    CHECK(size == 4 && eq(r, (int[]){24, 12, 8, 6}, 4));
    free(r);
    printf("✓ 测试1通过: [1,2,3,4] -> [24,12,8,6]\n");

    int n2[] = {-1, 1, 0, -3, 3};
    r = productExceptSelf(n2, 5, &size);
    CHECK(size == 5 && eq(r, (int[]){0, 0, 9, 0, 0}, 5));
    free(r);
    printf("✓ 测试2通过: [-1,1,0,-3,3] -> [0,0,9,0,0]\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
两次遍历。第一次存左边乘积，第二次乘上右边乘积。

图示：

    nums = [1, 2, 3, 4]

    ┌─────────────────────────────────────────┐
    │  第1遍(左乘积):                        │
    │  result = [1, 1, 2, 6]                │
    │                                          │
    │  第2遍(乘右乘积):                      │
    │  result[3] = 6 × 1 = 6                │
    │  result[2] = 2 × 4 = 8                │
    │  result[1] = 1 × 12 = 12              │
    │  result[0] = 1 × 24 = 24              │
    │                                          │
    │  结果: [24, 12, 8, 6]                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1) 不计输出数组
*/