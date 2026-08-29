"""
LeetCode 120. 三角形最小路径和 (Triangle)

题目描述：
给定一个三角形 triangle，找出自顶向下的最小路径和。
每一步只能移动到下一行中相邻的结点上。

示例：
输入：triangle = [[2],[3,4],[6,5,7],[4,1,8,3]]
输出：11
"""

from typing import List


class Solution:
    def minimumTotal(self, triangle: List[List[int]]) -> int:
        dp = triangle[-1][:]

        for i in range(len(triangle) - 2, -1, -1):
            for j in range(i + 1):
                dp[j] = triangle[i][j] + min(dp[j], dp[j + 1])

        return dp[0]


def test():
    s = Solution()
    assert s.minimumTotal([[2],[3,4],[6,5,7],[4,1,8,3]]) == 11
    print("✓ 测试1通过")
    assert s.minimumTotal([[-10]]) == -10
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
自底向上动态规划。从最后一行开始，每个位置取下方两个邻居的较小值。

图示：

    triangle = [[2],
                [3, 4],
                [6, 5, 7],
                [4, 1, 8, 3]]

    ┌─────────────────────────────────────────┐
    │  初始 dp = [4, 1, 8, 3] (最后一行)     │
    │                                          │
    │  倒数第二行：                           │
    │  dp[0] = 6 + min(4, 1) = 7             │
    │  dp[1] = 5 + min(1, 8) = 6             │
    │  dp[2] = 7 + min(8, 3) = 10            │
    │  dp = [7, 6, 10]                        │
    │                                          │
    │  倒数第三行：                           │
    │  dp[0] = 3 + min(7, 6) = 9             │
    │  dp[1] = 4 + min(6, 10) = 10           │
    │  dp = [9, 10]                           │
    │                                          │
    │  顶行：                                 │
    │  dp[0] = 2 + min(9, 10) = 11           │
    │                                          │
    │  结果 = 11                              │
    └─────────────────────────────────────────┘

时间复杂度：O(n²)，n 是三角形行数
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
