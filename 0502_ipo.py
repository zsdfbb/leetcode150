"""
LeetCode 502. IPO (IPO)

题目描述：
假设你是一名企业家，有 n 个投资项目可选。每个项目都有一个利润和一个最低资本要求。
你最初有 w 资本。完成最多 k 个项目，返回最终可以获得的最大资本。

示例：
输入：k = 2, w = 0, profits = [1,2,3], capital = [0,1,1]
输出：4
"""

from typing import List
import heapq


class Solution:
    def findMaximizedCapital(self, k: int, w: int, profits: List[int], capital: List[int]) -> int:
        projects = sorted(zip(capital, profits))
        heap = []
        idx = 0

        for _ in range(k):
            while idx < len(projects) and projects[idx][0] <= w:
                heapq.heappush(heap, -projects[idx][1])
                idx += 1
            if not heap:
                break
            w -= heapq.heappop(heap)

        return w


def test():
    s = Solution()
    assert s.findMaximizedCapital(2, 0, [1,2,3], [0,1,1]) == 4
    print("✓ 测试1通过")
    assert s.findMaximizedCapital(3, 0, [1,2,3], [0,1,2]) == 6
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
贪心+堆。每次选择当前资本能做的利润最大的项目。

图示：

    k=2, w=0, profits=[1,2,3], capital=[0,1,1]

    ┌─────────────────────────────────────────┐
    │  排序后：[(0,1), (1,2), (1,3)]         │
    │                                          │
    │  第1轮 (k=2):                           │
    │  w=0，能做 capital<=0 的项目            │
    │  可选：项目1 (利润1)                    │
    │  堆：[-1]                               │
    │  弹出 -1 → w = 0+1 = 1                 │
    │                                          │
    │  第2轮 (k=1):                           │
    │  w=1，能做 capital<=1 的项目            │
    │  可选：项目2 (利润2), 项目3 (利润3)    │
    │  堆：[-3, -2]                           │
    │  弹出 -3 → w = 1+3 = 4                 │
    │                                          │
    │  结果 = 4                               │
    └─────────────────────────────────────────┘

时间复杂度：O(n log n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
