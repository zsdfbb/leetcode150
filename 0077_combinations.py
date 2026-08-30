"""
LeetCode 77. 组合 (Combinations)

题目描述：
给定两个整数 n 和 k，返回范围 [1, n] 中所有可能的 k 个数的组合。
你可以按任何顺序返回答案。

示例：
输入：n = 4, k = 2
输出：[[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]

输入：n = 1, k = 1
输出：[[1]]
"""

from typing import List


class Solution:
    def combine(self, n: int, k: int) -> List[List[int]]:
        result = []
        path = []

        def backtrack(start: int):
            # 剪枝：剩余可选元素 (n - start + 1) < 还需要 (k - len(path)) 直接返回
            if len(path) == k:
                result.append(path[:])
                return
            # 剪枝：可用数字不够凑齐 k 个
            if n - start + 1 < k - len(path):
                return
            for i in range(start, n + 1):
                path.append(i)
                backtrack(i + 1)
                path.pop()

        backtrack(1)
        return result


def test():
    s = Solution()
    out1 = s.combine(4, 2)
    expected1 = [[1, 2], [1, 3], [1, 4], [2, 3], [2, 4], [3, 4]]
    assert sorted(out1) == sorted(expected1)
    print("✓ 测试1通过: n=4, k=2 共6组")
    out2 = s.combine(1, 1)
    assert out2 == [[1]]
    print("✓ 测试2通过: n=1, k=1")
    out3 = s.combine(5, 3)
    assert len(out3) == 10  # C(5,3) = 10
    print("✓ 测试3通过: n=5, k=3 共10组")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
回溯。维护一个递增路径 path，从 start 开始枚举数字加入 path，再递归到 i+1。
当 path 长度达到 k 时收集一份答案。

剪枝：
若剩余可选数 (n - start + 1) 不足以填满 path 到 k 个，提早返回，避免无谓递归。

图示：

    n = 4, k = 2

    回溯树：

              ┌── [1] ──┬── [1,2] ★
              │        ├── [1,3] ★
              │        └── [1,4] ★
    start=1 ──┤
              ├── [2] ──┬── [2,3] ★
              │        └── [2,4] ★
              └── [3] ──└── [3,4] ★

    ★ 表示 len(path)==k，收集答案

    剪枝示意 (n=5, k=3, 当前 path=[4], start=4):
    ┌──────────────────────────────────────┐
    │  path 长度 = 1, 还需 k - len = 2   │
    │  剩余可选 = n - start + 1 = 2       │
    │  2 < 2 ? 否, 仍尝试                │
    │                                      │
    │  若 start=5: 剩余=1, 1 < 2 → 剪枝  │
    └──────────────────────────────────────┘

时间复杂度：O(C(n, k) × k) — 组合数 × 每组长度
空间复杂度：O(k) — 递归栈 + 单条 path（不计输出）
"""

if __name__ == "__main__":
    test()
