"""
LeetCode 74. 搜索二维矩阵 (Search a 2D Matrix)

题目描述：
给你一个满足下述两条属性的 m x n 整数矩阵：
- 每行中的整数从左到右按非递减顺序排列。
- 每行的第一个整数大于前一行的最后一个整数。
给定一个整数 target，判断 target 是否在矩阵中。

示例：
输入：matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 3
输出：true
"""

from typing import List


class Solution:
    def searchMatrix(self, matrix: List[List[int]], target: int) -> bool:
        if not matrix or not matrix[0]:
            return False

        rows, cols = len(matrix), len(matrix[0])
        left, right = 0, rows * cols - 1

        while left <= right:
            mid = (left + right) // 2
            val = matrix[mid // cols][mid % cols]
            if val == target:
                return True
            elif val < target:
                left = mid + 1
            else:
                right = mid - 1

        return False


def test():
    s = Solution()
    assert s.searchMatrix([[1,3,5,7],[10,11,16,20],[23,30,34,60]], 3) == True
    print("✓ 测试1通过")
    assert s.searchMatrix([[1,3,5,7],[10,11,16,20],[23,30,34,60]], 13) == False
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
将二维矩阵视为一维数组进行二分查找。

图示：

    matrix = [[ 1,  3,  5,  7],
              [10, 11, 16, 20],
              [23, 30, 34, 60]]

    ┌─────────────────────────────────────────┐
    │  一维索引：                             │
    │  0  1  2  3  4  5  6  7  8  9 10 11    │
    │  1  3  5  7 10 11 16 20 23 30 34 60    │
    │                                          │
    │  target = 3:                            │
    │  mid=5, val=11 > 3, right=4           │
    │  mid=2, val=5 > 3, right=1            │
    │  mid=0, val=1 < 3, left=1            │
    │  mid=1, val=3 == 3 → 返回True        │
    └─────────────────────────────────────────┘

    坐标转换：
    行 = mid // cols
    列 = mid % cols

时间复杂度：O(log(m × n))
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
