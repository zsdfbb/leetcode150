"""
LeetCode 221. 最大正方形 (Maximal Square)

题目描述：
在一个由 '0' 和 '1' 组成的二维矩阵内，找到只包含 '1' 的最大正方形，并返回其面积。

示例：
输入：matrix = [["1","0","1","0","0"],["1","0","1","1","1"],["1","1","1","1","1"],["1","0","0","1","0"]]
输出：4
"""

from typing import List


class Solution:
    def maximalSquare(self, matrix: List[List[str]]) -> int:
        m,n = len(matrix), len(matrix[0])

        dp = [[0 for _ in range(n)] for _ in range(m)]
        max_side = 0

        for i in range(m):
            for j in range(n):
                left = 0
                if i > 0:
                    left = dp[i-1][j]

                up = 0
                if j > 0:
                    up = dp[i][j-1]

                tmp = 0
                if i > 0 and j > 0:
                    tmp = dp[i-1][j-1]

                if matrix[i][j] == "1":
                    dp[i][j] = min(tmp, left, up) + 1
                max_side = max(dp[i][j], max_side)

        return max_side * max_side


    def maximalSquare_v1(self, matrix: List[List[str]]) -> int:
        if not matrix:
            return 0

        rows, cols = len(matrix), len(matrix[0])
        dp = [[0] * (cols + 1) for _ in range(rows + 1)]
        max_side = 0

        for i in range(1, rows + 1):
            for j in range(1, cols + 1):
                if matrix[i-1][j-1] == '1':
                    dp[i][j] = min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1]) + 1
                    max_side = max(max_side, dp[i][j])

        return max_side * max_side


def test():
    s = Solution()
    matrix = [["1","0","1","0","0"],["1","0","1","1","1"],["1","1","1","1","1"],["1","0","0","1","0"]]
    assert s.maximalSquare(matrix) == 4
    print("✓ 测试1通过")
    assert s.maximalSquare([["0"]]) == 0
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
dp[i][j] 表示以 (i,j) 为右下角的最大正方形边长。
dp[i][j] = min(上, 左, 左上) + 1

图示：

    matrix = [
        ["1","0","1","0","0"],
        ["1","0","1","1","1"],
        ["1","1","1","1","1"],
        ["1","0","0","1","0"]
    ]

    ┌─────────────────────────────────────────┐
    │  dp 表格：                              │
    │  0  0  0  0  0  0                      │
    │  0  1  0  1  0  0                      │
    │  0  1  0  1  1  1                      │
    │  0  1  1  1  2  2                      │
    │  0  1  0  0  1  0                      │
    │                                          │
    │  最大边长 = 2，面积 = 4                 │
    └─────────────────────────────────────────┘

    为什么取 min？
    ┌─────────────────────────────────────────┐
    │  要形成正方形，需要三个方向都有足够长度 │
    │                                          │
    │  左上  上                                 │
    │    *   *                                 │
    │    *   ● (i,j)                           │
    │    *   *                                 │
    │   左                                    │
    │                                          │
    │  dp[i][j] = min(dp[i-1][j],            │
    │                 dp[i][j-1],             │
    │                 dp[i-1][j-1]) + 1       │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(m × n)
"""

if __name__ == "__main__":
    test()
