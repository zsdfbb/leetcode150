"""
LeetCode 46. 全排列 (Permutations)

题目描述：
给定一个不含重复数字的数组 nums，返回其所有可能的全排列。可以按任意顺序返回。

示例：
输入：nums = [1,2,3]
输出：[[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
"""

from typing import List


class Solution:
    def permute(self, nums: List[int]) -> List[List[int]]:
        result = []

        def backtrack(path, remaining):
            if not remaining:
                result.append(path[:])
                return

            for i in range(len(remaining)):
                path.append(remaining[i])
                backtrack(path, remaining[:i] + remaining[i+1:])
                path.pop()

        backtrack([], nums)
        return result


def test():
    s = Solution()
    result = s.permute([1,2,3])
    assert len(result) == 6
    assert [1,2,3] in result
    print("✓ 测试1通过")

    result = s.permute([0,1])
    assert len(result) == 2
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
回溯法。每次从剩余元素中选择一个加入路径。

图示：

    nums = [1, 2, 3]

    ┌─────────────────────────────────────────┐
    │  回溯树:                               │
    │                                          │
    │           []                            │
    │         / | \                           │
    │        1  2  3                          │
    │       /|\ /|\ /|\                      │
    │      23 13 12                          │
    │      |   |   |                         │
    │     [123][132][213]...                 │
    │                                          │
    │  共 3! = 6 种排列                      │
    └─────────────────────────────────────────┘

时间复杂度：O(n! × n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
