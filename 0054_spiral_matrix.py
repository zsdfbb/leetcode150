"""
LeetCode 54. 螺旋矩阵 (Spiral Matrix)

题目描述：
给你一个 m 行 n 列的矩阵 matrix，请按照顺时针螺旋顺序，返回矩阵中的所有元素。

示例：
输入：matrix = [[1,2,3],[4,5,6],[7,8,9]]
输出：[1,2,3,6,9,8,7,4,5]
"""

from typing import List


class Solution:
    def spiralOrder(self, matrix: List[List[int]]) -> List[int]:
        result = []
        if not matrix:
            return result

        top, bottom = 0, len(matrix) - 1
        left, right = 0, len(matrix[0]) - 1

        while top <= bottom and left <= right:
            for i in range(left, right + 1):
                result.append(matrix[top][i])
            top += 1

            for i in range(top, bottom + 1):
                result.append(matrix[i][right])
            right -= 1

            if top <= bottom:
                for i in range(right, left - 1, -1):
                    result.append(matrix[bottom][i])
                bottom -= 1

            if left <= right:
                for i in range(bottom, top - 1, -1):
                    result.append(matrix[i][left])
                left += 1

        return result


def test():
    s = Solution()
    assert s.spiralOrder([[1,2,3],[4,5,6],[7,8,9]]) == [1,2,3,6,9,8,7,4,5]
    print("✓ 测试1通过")
    assert s.spiralOrder([[1,2,3,4],[5,6,7,8],[9,10,11,12]]) == [1,2,3,4,8,12,11,10,9,5,6,7]
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
模拟螺旋路径，维护上下左右四个边界。

图示：

    matrix = [[1, 2, 3],
              [4, 5, 6],
              [7, 8, 9]]

    ┌─────────────────────────────────────────┐
    │  路径:                                  │
    │  → 1, 2, 3                             │
    │  ↓ 6, 9                                │
    │  ← 8, 7                                │
    │  ↑ 4                                   │
    │  → 5                                   │
    │                                          │
    │  边界变化:                              │
    │  top=0→1, bottom=2→1                  │
    │  left=0→1, right=2→1                  │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(1) 不计输出
"""

if __name__ == "__main__":
    test()
