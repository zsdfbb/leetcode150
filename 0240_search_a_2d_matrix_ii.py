"""
LeetCode 240. 搜索二维矩阵 II (Search a 2D Matrix II)

题目描述：
编写一个高效的算法来搜索 m x n 矩阵 matrix 中的一个目标值 target。
矩阵具有以下特性：每行的元素从左到右升序排列，每列的元素从上到下升序排列。

示例：
输入：matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 5
输出：true
"""

from typing import List


class Solution:
    def searchMatrix(self, matrix: List[List[int]], target: int) -> bool:
        if not matrix or not matrix[0]:
            return False

        rows, cols = len(matrix), len(matrix[0])
        row, col = 0, cols - 1

        while row < rows and col >= 0:
            if matrix[row][col] == target:
                return True
            elif matrix[row][col] > target:
                col -= 1
            else:
                row += 1

        return False


def test():
    s = Solution()
    matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]]
    assert s.searchMatrix(matrix, 5) == True
    print("✓ 测试1通过")
    assert s.searchMatrix(matrix, 20) == False
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
从右上角开始搜索。如果当前值大于target，向左移动；如果小于target，向下移动。

图示：

    matrix = [[ 1,  4,  7, 11, 15],
              [ 2,  5,  8, 12, 19],
              [ 3,  6,  9, 16, 22],
              [10, 13, 14, 17, 24],
              [18, 21, 23, 26, 30]]

    ┌─────────────────────────────────────────┐
    │  从右上角 (0,4) 开始：                 │
    │                                          │
    │  (0,4)=15 > 5 → 向左                  │
    │  (0,3)=11 > 5 → 向左                  │
    │  (0,2)=7 > 5 → 向左                   │
    │  (0,1)=4 < 5 → 向下                   │
    │  (1,1)=5 == 5 → 找到！                │
    └─────────────────────────────────────────┘

    为什么这样有效？
    ┌─────────────────────────────────────────┐
    │  右上角是行最大、列最小的元素         │
    │  比它大 → 只能往下找（行递增）        │
    │  比它小 → 只能往左找（列递减）        │
    │                                          │
    │  每次排除一行或一列，效率 O(m+n)       │
    └─────────────────────────────────────────┘

时间复杂度：O(m + n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
