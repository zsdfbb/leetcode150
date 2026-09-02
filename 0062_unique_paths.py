"""
LeetCode 62. 不同路径 (Unique Paths)

题目描述：
一个机器人位于 m x n 网格的左上角，每次只能向下或向右移动一步。
机器人试图达到网格的右下角。问总共有多少条不同的路径？

示例：
输入：m = 3, n = 7
输出：28
"""


class Solution:
    def uniquePaths(self, m: int, n: int) -> int:
        dp = [1] * n

        for i in range(1, m):
            for j in range(1, n):
                # dp[i-1][j] 用 上一轮的 dp[j] 替代
                # dp[i][j] = dp[i][j-1] + dp[i-1][j]
                dp[j] = dp[j-1] + dp[j]

        return dp[n-1]


    def uniquePaths_v1(self, m: int, n: int) -> int:
        dp = [[0 for _ in range(n)] for _ in range(m)]
        
        for i in range(n):
            dp[0][i] = 1
        
        for i in range(m):
            dp[i][0] = 1

        for i in range(1, m):
            for j in range(1, n):
                dp[i][j] = dp[i][j-1] + dp[i-1][j]

        return dp[m-1][n-1]

    def uniquePaths_v2(self, m: int, n: int) -> int:
        dp = [1] * n

        for i in range(1, m):
            for j in range(1, n):
                dp[j] += dp[j - 1]

        return dp[-1]


def test():
    s = Solution()
    assert s.uniquePaths(3, 7) == 28
    print("✓ 测试1通过: 3x7 -> 28")
    assert s.uniquePaths(3, 2) == 3
    print("✓ 测试2通过: 3x2 -> 3")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
动态规划。dp[j] 表示到达当前行第j列的路径数。

图示：

    m = 3, n = 3 的网格：

    ┌─────────────────────────────────────────┐
    │  1   1   1    ← 初始状态（第一行都是1）│
    │                                          │
    │  1   2   3    ← 第二行                  │
    │  1   3   6    ← 第三行                  │
    └─────────────────────────────────────────┘

    到达每个位置的路径数 = 上方 + 左方：

    ┌─────────────────────────────────────────┐
    │  [1, 1, 1]                              │
    │  [1, 1+1, 1+2] = [1, 2, 3]             │
    │  [1, 1+2, 3+3] = [1, 3, 6]             │
    │                                          │
    │  结果 = 6                               │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(n)（优化为一维数组）
"""

if __name__ == "__main__":
    test()
