"""
LeetCode 494. 目标和 (Target Sum)

题目描述：
给你一个整数数组 nums 和一个整 target。你需要构建一个表达式，可以在 nums 中的每个整数前添加 '+' 或 '-'，
然后将它们串联起来构造一个新的表达式。返回可以构造 target 的表达式的数目。

示例：
输入：nums = [1,1,1,1,1], target = 3
输出：5
"""

from typing import List


class Solution:
    def findTargetSumWays(self, nums: List[int], target: int) -> int:
        total = sum(nums)
        if (total + target) % 2 != 0 or total + target < 0:
            return 0

        n = (total + target) // 2
        dp = [0] * (n + 1)
        dp[0] = 1

        for num in nums:
            for j in range(n, num - 1, -1):
                dp[j] += dp[j - num]

        return dp[n]


def test():
    s = Solution()
    assert s.findTargetSumWays([1,1,1,1,1], 3) == 5
    print("✓ 测试1通过")
    assert s.findTargetSumWays([1], 1) == 1
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
转化为背包问题。设加号集合为P，减号集合为N，则 P-N=target, P+N=total，所以 P=(total+target)/2。

图示：

    nums = [1,1,1,1,1], target = 3

    ┌─────────────────────────────────────────┐
    │  total = 5, P = (5+3)/2 = 4           │
    │                                          │
    │  问题转化为：选若干数使其和为4         │
    │                                          │
    │  组合：                                 │
    │  [1,1,1,1] → +1+1+1+1-1 = 3          │
    │  ...共5种                              │
    └─────────────────────────────────────────┘

时间复杂度：O(n × P)
空间复杂度：O(P)
"""

if __name__ == "__main__":
    test()
