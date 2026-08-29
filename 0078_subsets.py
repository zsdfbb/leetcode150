"""
LeetCode 78. 子集 (Subsets)

题目描述：
给你一个整数数组 nums，数组中的元素互不相同。返回该数组所有可能的子集。

示例：
输入：nums = [1,2,3]
输出：[[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
"""

from typing import List


class Solution:
    def subsets(self, nums: List[int]) -> List[List[int]]:
        result = []

        def backtrack(start, path):
            result.append(path[:])

            for i in range(start, len(nums)):
                path.append(nums[i])
                backtrack(i + 1, path)
                path.pop()

        backtrack(0, [])
        return result


def test():
    s = Solution()
    result = s.subsets([1,2,3])
    assert len(result) == 8
    assert [] in result
    assert [1,2,3] in result
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
回溯法。每个元素有选或不选两种情况。

图示：

    nums = [1, 2, 3]

    ┌─────────────────────────────────────────┐
    │  回溯树:                               │
    │                                          │
    │           [] → 加入结果                 │
    │         / | \                           │
    │        1  2  3                          │
    │       /|  |                             │
    │      2 3  3                             │
    │      |                                   │
    │      3                                   │
    │                                          │
    │  所有子集:                              │
    │  [], [1], [1,2], [1,2,3],             │
    │  [1,3], [2], [2,3], [3]               │
    └─────────────────────────────────────────┘

时间复杂度：O(2^n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
