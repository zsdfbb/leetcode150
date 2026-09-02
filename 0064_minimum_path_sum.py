"""
LeetCode 64. 最小路径和 (Minimum Path Sum)

题目描述：
给定一个包含非负整数的 m x n 网格 grid，请找出一条从左上角到右下角的路径，
使得路径上的数字总和为最小。

示例：
输入：grid = [[1,3,1],[1,5,1],[4,2,1]]
输出：7
"""

from typing import List


class Solution:
    def minPathSum(self, grid: List[List[int]]) -> int:
        m,n = len(grid), len(grid[0])

        for i in range(m):
            for j in range(n):
                up = 0
                if i > 0:
                    up = grid[i-1][j]

                left = 0
                if j > 0:
                    left = grid[i][j-1]

                if i == 0:
                    grid[i][j] = grid[i][j] + left
                    continue

                if j == 0:
                    grid[i][j] = grid[i][j] + up
                    continue

                grid[i][j] = grid[i][j] + min(up, left)
                print("grid[{}][{}]: {}\n".format(i, j, grid[i][j]))

        return grid[m-1][n-1]

    def minPathSum_v1(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])

        for i in range(m):
            for j in range(n):
                if i == 0 and j == 0:
                    continue
                elif i == 0:
                    grid[i][j] += grid[i][j-1]
                elif j == 0:
                    grid[i][j] += grid[i-1][j]
                else:
                    grid[i][j] += min(grid[i-1][j], grid[i][j-1])

        return grid[m-1][n-1]


def test():
    s = Solution()
    assert s.minPathSum([[1,3,1],[1,5,1],[4,2,1]]) == 7
    print("✓ 测试1通过")
    assert s.minPathSum([[1,2,3],[4,5,6]]) == 12
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
原地修改grid，每个位置的值 = 当前值 + min(上方, 左方)。

图示：

    grid = [[1, 3, 1],
            [1, 5, 1],
            [4, 2, 1]]

    ┌─────────────────────────────────────────┐
    │  原始:          累积最小和:             │
    │  1  3  1        1  4  5                 │
    │  1  5  1   →    2  7  6                 │
    │  4  2  1        6  8  7                 │
    │                                          │
    │  结果 = 7                               │
    └─────────────────────────────────────────┘

    计算过程：
    ┌─────────────────────────────────────────┐
    │  (0,0)=1: 起点，不变                    │
    │  (0,1)=3: 1+3=4 (只能从左)             │
    │  (0,2)=1: 4+1=5 (只能从左)             │
    │  (1,0)=1: 1+1=2 (只能从上)             │
    │  (1,1)=5: min(2,4)+5=7 (上或左)        │
    │  (1,2)=1: min(7,6)+1=6 (上或左)        │
    │  (2,0)=4: 2+4=6 (只能从上)             │
    │  (2,1)=2: min(6,7)+2=8 (上或左)        │
    │  (2,2)=1: min(8,6)+1=7 (上或左)        │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(1)（原地修改）
"""

if __name__ == "__main__":
    test()
