"""
LeetCode 39. 组合总和 (Combination Sum)

题目描述：
给你一个无重复元素的数组 candidates 和一个目标数 target，找出可以使数组中数字和为 target 的所有组合。
同一个数字可以无限制重复被选取。

示例：
输入：candidates = [2,3,6,7], target = 7
输出：[[2,2,3],[7]]
"""

from typing import List


class Solution:
    def combinationSum(self, candidates: List[int], target: int) -> List[List[int]]:
        result = []

        def backtrack(start, path, remaining):
            if remaining == 0:
                result.append(path[:])
                return
            if remaining < 0:
                return

            for i in range(start, len(candidates)):
                path.append(candidates[i])
                backtrack(i, path, remaining - candidates[i])
                path.pop()

        backtrack(0, [], target)
        return result


def test():
    s = Solution()
    result = s.combinationSum([2,3,6,7], 7)
    assert sorted([sorted(x) for x in result]) == sorted([sorted(x) for x in [[2,2,3],[7]]])
    print("✓ 测试1通过")

    result = s.combinationSum([2,3,5], 8)
    assert len(result) == 3
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
回溯法。每个数字可以重复使用，所以递归时从当前位置开始。

图示：

    candidates = [2, 3, 6, 7], target = 7

    ┌─────────────────────────────────────────┐
    │  回溯树:                               │
    │                                          │
    │          []                             │
    │         / |  \  \                       │
    │       2   3   6   7  → 找到 [7]        │
    │      /    |                               │
    │    2,2   3,3                             │
    │    /     (6>7,跳过)                     │
    │  2,2,2                                   │
    │   (6<7,继续)                            │
    │  2,2,2,2 (8>7,回溯)                    │
    │  2,2,3 → 7 ✓ 找到 [2,2,3]             │
    └─────────────────────────────────────────┘

时间复杂度：O(target^(n/min(candidates)))
空间复杂度：O(target/min(candidates))
"""

if __name__ == "__main__":
    test()
