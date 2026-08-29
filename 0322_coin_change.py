"""
LeetCode 322. 零钱兑换 (Coin Change)

题目描述：
给你一个整数数组 coins，表示不同面额的硬币；以及一个整数 amount，表示总金额。
计算并返回可以凑成总金额所需的最少的硬币个数。

示例：
输入：coins = [1, 2, 5], amount = 11
输出：3
"""

from typing import List


class Solution:
    def coinChange(self, coins: List[int], amount: int) -> int:
        dp = [float('inf')] * (amount + 1)
        dp[0] = 0

        for i in range(1, amount + 1):
            for coin in coins:
                if coin <= i and dp[i - coin] != float('inf'):
                    dp[i] = min(dp[i], dp[i - coin] + 1)

        return dp[amount] if dp[amount] != float('inf') else -1


def test():
    s = Solution()
    assert s.coinChange([1,2,5], 11) == 3
    print("✓ 测试1通过")
    assert s.coinChange([2], 3) == -1
    print("✓ 测试2通过")
    assert s.coinChange([1], 0) == 0
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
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
"""

if __name__ == "__main__":
    test()
