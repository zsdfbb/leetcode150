"""
LeetCode 433. 最小基因变化 (Minimum Genetic Mutation)

题目描述：
基因序列可以表示为一条由 8 个字符组成的字符串，其中每个字符都是 'A'、'C'、'G'、'T' 之一。
假设我们需要调查从基因序列 start 变为 end 所发生的基因变化。一次基因变化意味着
该基因序列中的一个字符发生了变化。
同时，给定一个银行 bank，记载所有有效的基因变化，只有 bank 中的基因才是有效的。
请你计算从 start 到 end 最少需要多少次基因变化。如果无法完成，返回 -1。
注意：start 不必在 bank 中，但 end 必须存在于 bank 中。

示例：
输入：start = "AACCGGTT", end = "AACCGGTA", bank = ["AACCGGTA"]
输出：1

输入：start = "AACCGGTT", end = "AAACGGTA", bank = ["AACCGGTA","AACCGCTA","AAACGGTA"]
输出：2
"""

from typing import List
from collections import deque


class Solution:
    def minMutation(self, start: str, end: str, bank: List[str]) -> int:
        bank_set = set(bank)
        if end not in bank_set:
            return -1

        genes = ['A', 'C', 'G', 'T']
        queue = deque([(start, 0)])
        bank_set.discard(start)  # start 不必在 bank，但删除它避免无效匹配

        while queue:
            gene, steps = queue.popleft()
            if gene == end:
                return steps
            chars = list(gene)
            for i in range(len(chars)):
                original = chars[i]
                for g in genes:
                    if g == original:
                        continue
                    chars[i] = g
                    nxt = ''.join(chars)
                    if nxt in bank_set:
                        queue.append((nxt, steps + 1))
                        bank_set.remove(nxt)
                chars[i] = original

        return -1


def test():
    s = Solution()
    assert s.minMutation("AACCGGTT", "AACCGGTA", ["AACCGGTA"]) == 1
    print("✓ 测试1通过: 一次变化即可")
    assert s.minMutation(
        "AACCGGTT", "AAACGGTA",
        ["AACCGGTA", "AACCGCTA", "AAACGGTA"]
    ) == 2
    print("✓ 测试2通过: 两次变化")
    assert s.minMutation("AAAAACCC", "CCCCCCCC", ["AAAACCCC","AAACCCCC","AACCCCCC","ACCCCCCC","CCCCCCCC"]) == 5
    print("✓ 测试3通过: 5次变化")
    assert s.minMutation("AACCGGTT", "AACCGGTA", []) == -1
    print("✓ 测试4通过: 字典为空且 end 不在 → -1")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
与 LC 127 单词接龙完全相同的 BFS 框架。
把每个基因序列看作图中的一个节点；两节点之间有一条边，当且仅当两序列只有一个字符不同。
从 start 出发做 BFS，第一次访问到 end 时的步数即为最小基因变化次数。

实现技巧：
基因字符只可能是 'A'/'C'/'G'/'T' 共 4 种，因此每位只需尝试 3 个其它字符，比 LC 127 的 25 个更少。
访问过的基因立即从 bank_set 移除，避免重复入队。

图示：

    start = "AACCGGTT", end = "AAACGGTA"
    bank = ["AACCGGTA","AACCGCTA","AAACGGTA"]

    BFS 搜索图：

    ┌───────────────────────────────────────────┐
    │  Level 0 (step=0): AACCGGTT               │
    │      │                                    │
    │      │ 一次变化可达的基因:                 │
    │      │   AAACGGTT  AACCAGTT  ...          │
    │      │ 在 bank 的只有 AACCGCTA             │
    │      ▼                                    │
    │  Level 1 (step=1): AACCGCTA               │
    │      │                                    │
    │      ▼                                    │
    │  Level 2 (step=2): AAACGGTA  ★ 找到 end   │
    └───────────────────────────────────────────┘

    逐位替换示意（从 "AACCGGTT" 出发）:
    ┌───────────────────────────────────────────┐
    │  _ACCGGTT: CACCGGTT GACCGGTT TACCGGTT    │
    │  A_CCGGTT: 8 个                          │
    │  ...                                      │
    │  共 8 × 3 = 24 种候选                    │
    │  其中命中 bank 的只有 AACCGCTA            │
    └───────────────────────────────────────────┘

时间复杂度：O(L × 4 × N) — L=8（基因长度），N 为 bank 大小
空间复杂度：O(N) — bank 集合 + 队列
"""

if __name__ == "__main__":
    test()
