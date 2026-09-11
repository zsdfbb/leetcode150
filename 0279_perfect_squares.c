/*
LeetCode 279. 完全平方数 (Perfect Squares)

题目描述：
给你一个整数 n，返回和为 n 的完全平方数的最少数量。

示例：
输入: n = 12
输出: 3
*/
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int numSquares(int n) {
    int *dp = malloc((size_t)(n + 1) * sizeof(int));
    dp[0] = 0;

    for (int i = 1; i <= n; i++) {
        dp[i] = INT_MAX;
        for (int j = 1; j * j <= i; j++) {
            int cand = dp[i - j * j] + 1;
            if (cand < dp[i]) dp[i] = cand;
        }
    }

    int res = dp[n];
    free(dp);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(numSquares(12) == 3);
    printf("✓ 测试1通过\n");

    CHECK(numSquares(13) == 2);
    printf("✓ 测试2通过\n");

    CHECK(numSquares(0) == 0);
    CHECK(numSquares(1) == 1);
    printf("✓ 测试3通过: 边界 0 和 1\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
动态规划。dp[i] 表示和为 i 的最少完全平方数个数。

图示：

    n = 12

    ┌─────────────────────────────────────────┐
    │  dp[0] = 0                              │
    │  dp[1] = 1 (1²)                        │
    │  dp[2] = 2 (1²+1²)                     │
    │  dp[3] = 3 (1²+1²+1²)                  │
    │  dp[4] = 1 (2²)                        │
    │  ...                                    │
    │  dp[12] = 3 (4+4+4 或 9+1+1+1)        │
    │                                          │
    │  结果: 3 (2²+2²+2² = 12)              │
    └─────────────────────────────────────────┘

时间复杂度：O(n × √n)
空间复杂度：O(n)
*/