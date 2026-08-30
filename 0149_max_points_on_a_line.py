"""
LeetCode 149. 直线上最多的点数 (Max Points on a Line)

题目描述：
给你一个数组 points ，其中 points[i] = [xi, yi] 表示 X-Y 平面上的一个点。
求最多有多少个点位于同一条直线上。

示例：
输入：points = [[1,1],[2,2],[3,3]]
输出：3

输入：points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]
输出：4
"""

from typing import List
from math import gcd


class Solution:
    def maxPoints(self, points: List[List[int]]) -> int:
        n = len(points)
        if n <= 2:
            return n

        def reduce(dy: int, dx: int) -> tuple:
            """把斜率约分到最简，并统一符号：dx < 0 时整体取反。"""
            if dx == 0:
                # 垂直线：用 (1, 0) 作为唯一标记，避免 (0, 0)
                return (1, 0)
            if dy == 0:
                # 水平线：统一标记为 (0, 1)
                return (0, 1)
            g = gcd(abs(dy), abs(dx))
            dy //= g
            dx //= g
            if dx < 0:
                dy, dx = -dy, -dx
            return (dy, dx)

        best = 0
        for i in range(n):
            slope_count = {}
            same = 1  # 与 points[i] 重合的点
            for j in range(i + 1, n):
                dy = points[j][1] - points[i][1]
                dx = points[j][0] - points[i][0]
                if dy == 0 and dx == 0:
                    same += 1
                    continue
                key = reduce(dy, dx)
                slope_count[key] = slope_count.get(key, 0) + 1

            if not slope_count:
                # 所有点都与 i 重合
                best = max(best, same)
                continue

            local_best = max(slope_count.values())
            best = max(best, local_best + same)

        return best


def test():
    s = Solution()
    # 三点共线
    assert s.maxPoints([[1,1],[2,2],[3,3]]) == 3
    print("✓ 测试1通过: 三点共线 = 3")

    # 官方用例：4 点共线
    assert s.maxPoints([[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]) == 4
    print("✓ 测试2通过: 官方用例 = 4")

    # 全部重合
    assert s.maxPoints([[0,0],[0,0],[0,0]]) == 3
    print("✓ 测试3通过: 全部重合 = 3")

    # 垂直线
    assert s.maxPoints([[1,1],[1,2],[1,3],[2,1]]) == 3
    print("✓ 测试4通过: 垂直线 = 3")

    # 边界：1 个点
    assert s.maxPoints([[0,0]]) == 1
    print("✓ 测试5通过: 单点 = 1")

    # 边界：空
    assert s.maxPoints([]) == 0
    print("✓ 测试6通过: 空数组 = 0")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
枚举每个点 i 作为"基准点"，统计其他点与它连线的斜率，相同斜率的点一定共线。
斜率用约分后的 (dy, dx) 元组表示，避免浮点数精度问题。
最后答案 = max(某斜率计数 + 重合点数)。

斜率约分：
    ┌─────────────────────────────────────────┐
    │  dx = 0        → (1, 0)   垂直线       │
    │  dy = 0        → (0, 1)   水平线       │
    │  否则          → 约分后，dx<0 时取反    │
    └─────────────────────────────────────────┘

    用 gcd(dy, dx) 约分；dx < 0 时整体取反，确保 (1,1) 和 (-1,-1)
    映射到同一个键。

图示（官方用例）：

    ┌─────────────────────────────────────────────┐
    │  points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]
    │                                              │
    │  以 (1,1) 为基准，斜率统计：                │
    │    (3,2)-(1,1): (1,2)   → [3,2]              │
    │    (5,3)-(1,1): (2,4)=(1,2) → [5,3]          │
    │    (4,1)-(1,1): (0,3)=(0,1) → [4,1]          │
    │    (2,3)-(1,1): (2,1)   → [2,3]              │
    │    (1,4)-(1,1): (3,0)=(1,0) → [1,4]          │
    │                                              │
    │  相同斜率 (1,2) 出现 2 次：                  │
    │    [1,1], [3,2], [5,3] 共线 → 3 个点        │
    │                                              │
    │  以 (3,2) 为基准：                          │
    │    (5,3)-(3,2): (1,2)                        │
    │    (2,3)-(3,2): (1,-1)=(-1,1)                │
    │    (1,4)-(3,2): (2,-2)=(1,-1)=(-1,1)         │
    │    ...                                       │
    │  斜率 (1,2): 2 个 (含基准点)                 │
    │  斜率 (-1,1): 3 个 (含基准点)                │
    │                                              │
    │  → 共线点 = [3,2],[1,4],[2,3]? 实际答案 4    │
    └─────────────────────────────────────────────┘

    注：官方用例的答案 4 出现在某基准点对应的斜率上；
    这里的关键是处理垂直线 (1,0) 与水平线 (0,1) 的统一表示。

时间复杂度：O(n^2)
空间复杂度：O(n) — 每轮的哈希表最多 O(n)
"""

if __name__ == "__main__":
    test()