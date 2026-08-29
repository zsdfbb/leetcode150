"""
LeetCode 73. 矩阵置零 (Set Matrix Zeroes)

题目描述：
给定一个 m x n 的矩阵，如果一个元素为 0，则将其所在行和列的所有元素都设为 0。请使用原地算法。

示例：
输入：matrix = [[1,1,1],[1,0,1],[1,1,1]]
输出：[[1,0,1],[0,0,0],[1,0,1]]
"""

from typing import List


class Solution:
    def setZeroes(self, matrix: List[List[int]]) -> None:
        rows, cols = len(matrix), len(matrix[0])
        first_row_zero = False
        first_col_zero = False

        for i in range(rows):
            if matrix[i][0] == 0:
                first_col_zero = True
        for j in range(cols):
            if matrix[0][j] == 0:
                first_row_zero = True

        for i in range(1, rows):
            for j in range(1, cols):
                if matrix[i][j] == 0:
                    matrix[i][0] = 0
                    matrix[0][j] = 0

        for i in range(1, rows):
            for j in range(1, cols):
                if matrix[i][0] == 0 or matrix[0][j] == 0:
                    matrix[i][j] = 0

        if first_row_zero:
            for j in range(cols):
                matrix[0][j] = 0
        if first_col_zero:
            for i in range(rows):
                matrix[i][0] = 0


def test():
    s = Solution()
    matrix = [[1,1,1],[1,0,1],[1,1,1]]
    s.setZeroes(matrix)
    assert matrix == [[1,0,1],[0,0,0],[1,0,1]]
    print("✓ 测试1通过")

    matrix = [[0,1,2,0],[3,4,5,2],[1,3,1,5]]
    s.setZeroes(matrix)
    assert matrix == [[0,0,0,0],[0,4,5,0],[0,3,1,0]]
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
用第一行和第一列作为标记，记录哪些行和列需要置零。

图示：

    matrix = [[1, 1, 1],
              [1, 0, 1],
              [1, 1, 1]]

    ┌─────────────────────────────────────────┐
    │  第1步: 检查第一行/列是否有0          │
    │  第一行: 无0, first_row_zero=False     │
    │  第一列: 无0, first_col_zero=False     │
    │                                          │
    │  第2步: 用第一行/列标记                │
    │  matrix[1][1]=0 → 标记行1列1          │
    │  matrix[1][0]=0, matrix[0][1]=0        │
    │                                          │
    │  第3步: 根据标记置零                   │
    │  matrix[1][1]=0 (原位置)              │
    │  matrix[1][0]=0, matrix[0][1]=0        │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
