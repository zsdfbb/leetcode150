/*
LeetCode 494. 目标和 (Target Sum)

题目描述：
给你一个整数数组 nums 和一个整 target。你需要构建一个表达式，可以在 nums 中的每个整数前添加 '+' 或 '-'，
然后将它们串联起来构造一个新的表达式。返回可以构造 target 的表达式的数目。

示例：
输入：nums = [1,1,1,1,1], target = 3
输出：5
*/
#include <stdio.h>
#include <stdlib.h>

int findTargetSumWays(int *nums, int numsSize, int target) {
    int total = 0;
    for (int i = 0; i < numsSize; i++) total += nums[i];

    int K = total + target;
    if (K % 2 != 0 || K < 0) return 0;
    int P = K / 2;

    int *dp = calloc((size_t)P + 1, sizeof(int));
    dp[0] = 1;

    for (int i = 0; i < numsSize; i++) {
        for (int j = P; j >= nums[i]; j--) {
            dp[j] += dp[j - nums[i]];
        }
    }

    int res = dp[P];
    free(dp);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {1, 1, 1, 1, 1};
    CHECK(findTargetSumWays(n1, 5, 3) == 5);
    printf("✓ 测试1通过\n");

    int n2[] = {1};
    CHECK(findTargetSumWays(n2, 1, 1) == 1);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
转化为背包问题。设加号集合为P，减号集合为N，则 P-N=target, P+N=total，所以 P=(total+target)/2。

图示：

    nums = [1,1,1,1,1], target = 3

    ┌─────────────────────────────────────────┐
    │  total = 5, P = (5+3)/2 = 4           │
    │                                          │
    │  问题转化为：选若干数使其和为4         │
    │                                          │
    │  组合：                                 │
    │  [1,1,1,1] → +1+1+1+1-1 = 3          │
    │  ...共5种                              │
    └─────────────────────────────────────────┘

时间复杂度：O(n × P)
空间复杂度：O(P)
*/