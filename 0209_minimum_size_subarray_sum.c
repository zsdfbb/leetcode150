/*
LeetCode 209. 长度最小的子数组 (Minimum Size Subarray Sum)

题目描述：
给定一个含有 n 个正整数的数组和一个正整数 target。
找出该数组中满足其和 ≥ target 的长度最小的连续子数组 [numsl, numsl+1, ..., numsr-1, numsr]，并返回其长度。

示例：
输入：target = 7, nums = [2,3,1,2,4,3]
输出：2
*/
#include <stdio.h>
#include <stdlib.h>

int minSubArrayLen(int target, int* nums, int numsSize) {
    int left = 0;
    int total = 0;
    int min_len = numsSize + 1;

    for (int right = 0; right < numsSize; right++) {
        total += nums[right];
        while (total >= target) {
            int len = right - left + 1;
            if (len < min_len) min_len = len;
            total -= nums[left];
            left++;
        }
    }

    return min_len == numsSize + 1 ? 0 : min_len;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {2, 3, 1, 2, 4, 3};
    CHECK(minSubArrayLen(7, n1, 6) == 2);
    printf("✓ 测试1通过\n");

    int n2[] = {1, 4, 4};
    CHECK(minSubArrayLen(4, n2, 3) == 1);
    printf("✓ 测试2通过\n");

    int n3[] = {1, 1, 1, 1, 1, 1, 1, 1};
    CHECK(minSubArrayLen(11, n3, 8) == 0);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
滑动窗口。扩展右边界累加，超过target时收缩左边界。

图示：

    target = 7, nums = [2, 3, 1, 2, 4, 3]

    ┌─────────────────────────────────────────┐
    │  右扩 [2,3,1,2] sum=8 >= 7            │
    │  收缩 [3,1,2] sum=6 < 7              │
    │  右扩 [3,1,2,4] sum=10 >= 7           │
    │  收缩 [1,2,4] sum=7 >= 7, len=3      │
    │  收缩 [2,4] sum=6 < 7                │
    │  右扩 [2,4,3] sum=9 >= 7, len=3      │
    │  收缩 [4,3] sum=7 >= 7, len=2        │
    │                                          │
    │  最小长度 = 2 ([4,3] 或 [2,4,3]前)   │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/