"""
LeetCode 200. 岛屿数量 (Number of Islands)

题目描述：
给你一个由 '1'（陆地）和 '0'（水）组成的二维网格，请你计算网格中岛屿的数量。
岛屿总是被水包围，并且每座岛屿只能由水平方向和/或垂直方向上相邻的陆地连接形成。

示例：
输入：grid = [["1","1","1","1","0"],["1","1","0","1","0"],["1","1","0","0","0"],["0","0","0","0","0"]]
输出：1
"""

from typing import List


class Solution:
    def numIslands(self, grid: List[List[str]]) -> int:
        if not grid:
            return 0

        rows, cols = len(grid), len(grid[0])
        count = 0

        def dfs(r, c):
            if r < 0 or r >= rows or c < 0 or c >= cols or grid[r][c] != '1':
                return
            grid[r][c] = '0'
            dfs(r+1, c)
            dfs(r-1, c)
            dfs(r, c+1)
            dfs(r, c-1)

        for i in range(rows):
            for j in range(cols):
                if grid[i][j] == '1':
                    count += 1
                    dfs(i, j)

        return count


def test():
    s = Solution()
    grid = [["1","1","1","1","0"],["1","1","0","1","0"],["1","1","0","0","0"],["0","0","0","0","0"]]
    assert s.numIslands(grid) == 1
    print("✓ 测试1通过")

    grid = [["1","1","0","0","0"],["1","1","0","0","0"],["0","0","1","0","0"],["0","0","0","1","1"]]
    assert s.numIslands(grid) == 3
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
遍历网格，遇到'1'时DFS将整个岛屿淹没，计数+1。

图示：

    grid = [["1","1","0","0","0"],
            ["1","1","0","0","0"],
            ["0","0","1","0","0"],
            ["0","0","0","1","1"]]

    ┌─────────────────────────────────────────┐
    │  1 1 0 0 0    遍历到(0,0)='1'        │
    │  1 1 0 0 0    → DFS淹没整个岛屿      │
    │  0 0 1 0 0    → count = 1             │
    │  0 0 0 1 1                              │
    │                                          │
    │  继续遍历到(2,2)='1'                  │
    │  → DFS淹没 → count = 2                │
    │                                          │
    │  遍历到(3,3)='1'                      │
    │  → DFS淹没 → count = 3                │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(m × n) 最坏情况
"""

if __name__ == "__main__":
    test()
