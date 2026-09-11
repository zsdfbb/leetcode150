/*
LeetCode 300. 最长递增子序列 (Longest Increasing Subsequence)

题目描述：
给你一个整数数组 nums，找到其中最长严格递增子序列的长度。

示例：
输入: nums = [10,9,2,5,3,7,101,18]
输出: 4
*/
#include <stdio.h>
#include <stdlib.h>

/* 在升序数组 tails[0..len-1] 中找第一个 >= num 的位置（lower_bound） */
static int lower_bound(int *tails, int len, int num) {
    int lo = 0, hi = len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (tails[mid] < num) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int lengthOfLIS(int* nums, int numsSize) {
    int *tails = malloc((size_t)numsSize * sizeof(int));
    int m = 0;

    for (int i = 0; i < numsSize; i++) {
        int pos = lower_bound(tails, m, nums[i]);
        if (pos == m) tails[m++] = nums[i];
        else tails[pos] = nums[i];
    }

    free(tails);
    return m;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {10, 9, 2, 5, 3, 7, 101, 18};
    CHECK(lengthOfLIS(n1, 8) == 4);
    printf("✓ 测试1通过\n");

    int n2[] = {0, 1, 0, 3, 2, 3};
    CHECK(lengthOfLIS(n2, 6) == 4);
    printf("✓ 测试2通过\n");

    int n3[] = {7, 7, 7, 7, 7};
    CHECK(lengthOfLIS(n3, 5) == 1);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
贪心+二分查找。维护一个 tails 数组，tails[i] 表示长度为 i+1 的递增子序列的最小末尾元素。

图示：

    nums = [10, 9, 2, 5, 3, 7, 101, 18]

    ┌─────────────────────────────────────────┐
    │  num=10: tails = [10]                  │
    │  num=9:  tails = [9]    (替换10)       │
    │  num=2:  tails = [2]    (替换9)        │
    │  num=5:  tails = [2, 5] (追加)        │
    │  num=3:  tails = [2, 3] (替换5)       │
    │  num=7:  tails = [2, 3, 7] (追加)     │
    │  num=101: tails = [2, 3, 7, 101] (追加)│
    │  num=18: tails = [2, 3, 7, 18] (替换) │
    │                                          │
    │  最终长度 = 4                           │
    │  一种LIS: [2, 3, 7, 18]               │
    └─────────────────────────────────────────┘

时间复杂度：O(n log n)
空间复杂度：O(n)
*/