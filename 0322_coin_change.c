/*
LeetCode 322. 零钱兑换 (Coin Change)

题目描述：
给你一个整数数组 coins，表示不同面额的硬币；以及一个整数 amount，表示总金额。
计算并返回可以凑成总金额所需的最少的硬币个数。

示例：
输入: coins = [1, 2, 5], amount = 11
输出: 3
*/
#include <stdio.h>
#include <stdlib.h>

int coinChange(int* coins, int coinsSize, int amount) {
    /* dp[i] 表示凑成金额 i 的最少硬币数，初始化为不可能值 amount+1（相当于无穷大） */
    int *dp = malloc((size_t)(amount + 1) * sizeof(int));
    for (int i = 0; i <= amount; i++) dp[i] = amount + 1;
    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int j = 0; j < coinsSize; j++) {
            if (coins[j] <= i && dp[i - coins[j]] != amount + 1) {
                int cand = dp[i - coins[j]] + 1;
                if (cand < dp[i]) dp[i] = cand;
            }
        }
    }

    int res = dp[amount] > amount ? -1 : dp[amount];
    free(dp);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int c1[] = {1, 2, 5};
    CHECK(coinChange(c1, 3, 11) == 3);
    printf("✓ 测试1通过\n");

    int c2[] = {2};
    CHECK(coinChange(c2, 1, 3) == -1);
    printf("✓ 测试2通过\n");

    int c3[] = {1};
    CHECK(coinChange(c3, 1, 0) == 0);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
完全背包问题。dp[i] 表示凑成金额 i 的最少硬币数。

图示：

    coins = [1, 2, 5], amount = 11

    ┌─────────────────────────────────────────┐
    │  dp[0] = 0                              │
    │  dp[1] = 1 (1)                         │
    │  dp[2] = 1 (2)                         │
    │  dp[3] = 2 (1+2)                       │
    │  dp[4] = 2 (2+2)                       │
    │  dp[5] = 1 (5)                         │
    │  ...                                    │
    │  dp[11] = 3 (5+5+1)                    │
    │                                          │
    │  结果: 3                                │
    └─────────────────────────────────────────┘

时间复杂度：O(amount × n)，n是硬币种类数
空间复杂度：O(amount)
*/