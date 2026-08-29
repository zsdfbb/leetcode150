"""
LeetCode 279. 完全平方数 (Perfect Squares)

题目描述：
给你一个整数 n，返回和为 n 的完全平方数的最少数量。

示例：
输入：n = 12
输出：3
"""

class Solution:
    def numSquares(self, n: int) -> int:
        dp = [float('inf')] * (n + 1)
        dp[0] = 0

        for i in range(1, n + 1):
            j = 1
            while j * j <= i:
                dp[i] = min(dp[i], dp[i - j * j] + 1)
                j += 1

        return dp[n]


def test():
    s = Solution()
    assert s.numSquares(12) == 3
    print("✓ 测试1通过")
    assert s.numSquares(13) == 2
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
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
"""

if __name__ == "__main__":
    test()
