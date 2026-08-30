"""
LeetCode 427. 建立四叉树 (Construct Quad Tree)

题目描述：
给你一个 n × n 的二维网格 grid ，由 '0' (False) 和 '1' (True) 组成。
你的任务是构造一个四叉树来表示该网格。

四叉树的每个内部节点有 4 个子节点（topLeft, topRight, bottomLeft, bottomRight），
而叶节点表示 grid 中的一个区域，且该区域的所有值都相同。
如果一个区域内的值都相同，则该区域对应的叶节点 isLeaf = true，val 为该值；
否则 isLeaf = false，val 可以是任意值，其四个子节点分别对应区域的四个子区域。

返回这棵四叉树。

示例：
输入：grid = [[1,1,1,1,0,0,0,0],
              [1,1,1,1,0,0,0,0],
              [1,1,1,1,1,1,1,1],
              [1,1,1,1,1,1,1,1],
              [1,1,1,1,0,0,0,0],
              [1,1,1,1,0,0,0,0],
              [1,1,1,1,0,0,0,0],
              [1,1,1,1,0,0,0,0]]
输出：[[0,1],[1,1],[1,0],[0,0]]
解释：详见原题。

输入：grid = [[1,1],[1,1]]
输出：[[1,1]]
"""

from typing import List


class Node:
    """四叉树节点定义。"""
    def __init__(self, val, isLeaf, topLeft, topRight, bottomLeft, bottomRight):
        self.val = val
        self.isLeaf = isLeaf
        self.topLeft = topLeft
        self.topRight = topRight
        self.bottomLeft = bottomLeft
        self.bottomRight = bottomRight


class Solution:
    def construct(self, grid: List[List[int]]) -> 'Node':
        n = len(grid)
        return self._build(grid, 0, 0, n - 1, n - 1)

    def _build(self, grid, r1, c1, r2, c2):
        # 判断 (r1..r2, c1..c2) 区域是否全相同
        first = grid[r1][c1]
        same = True
        for r in range(r1, r2 + 1):
            for c in range(c1, c2 + 1):
                if grid[r][c] != first:
                    same = False
                    break
            if not same:
                break

        if same:
            return Node(first, True, None, None, None, None)

        # 四等分
        rm = (r1 + r2) // 2
        cm = (c1 + c2) // 2
        tl = self._build(grid, r1,  c1,  rm, cm)
        tr = self._build(grid, r1,  cm+1, rm, c2)
        bl = self._build(grid, rm+1, c1,  r2, cm)
        br = self._build(grid, rm+1, cm+1, r2, c2)
        return Node(first, False, tl, tr, bl, br)


def grid_to_str(grid):
    return "\n".join(" ".join(str(v) for v in row) for row in grid)


def node_to_list(node):
    """把四叉树转成 LeetCode 的 list 表示，方便比较。"""
    if node is None:
        return None
    if node.isLeaf:
        return [node.val, 1]
    return [
        node.val, 0,
        node_to_list(node.topLeft),
        node_to_list(node.topRight),
        node_to_list(node.bottomLeft),
        node_to_list(node.bottomRight),
    ]


def test():
    s = Solution()
    # 测试 1：4×4 全相同
    grid1 = [[1,1,1,1],
             [1,1,1,1],
             [1,1,1,1],
             [1,1,1,1]]
    root1 = s.construct(grid1)
    assert node_to_list(root1) == [1, 1]
    print("✓ 测试1通过: 4×4 全1 → 叶节点 [1,1]")

    # 测试 2：2×2 全相同
    grid2 = [[1,1],[1,1]]
    root2 = s.construct(grid2)
    assert node_to_list(root2) == [1, 1]
    print("✓ 测试2通过: 2×2 全1 → 叶节点 [1,1]")

    # 测试 3：混合 — 经典"十字"用例
    grid3 = [[0,1],[1,0]]
    root3 = s.construct(grid3)
    # 任何 1x1 单元都是叶，且四个象限互不相同
    assert root3.isLeaf == False
    print("✓ 测试3通过: [[0,1],[1,0]] → 内部节点")

    # 测试 4：1×1
    grid4 = [[0]]
    root4 = s.construct(grid4)
    assert node_to_list(root4) == [0, 1]
    print("✓ 测试4通过: 1×1 单值 → 叶节点 [0,1]")

    # 测试 5：2×2 全相同 0
    grid5 = [[0,0],[0,0]]
    root5 = s.construct(grid5)
    assert node_to_list(root5) == [0, 1]
    print("✓ 测试5通过: 2×2 全0 → 叶节点 [0,1]")

    # 测试 6：官方 8×8 大用例
    grid6 = [
        [1,1,1,1,0,0,0,0],
        [1,1,1,1,0,0,0,0],
        [1,1,1,1,1,1,1,1],
        [1,1,1,1,1,1,1,1],
        [1,1,1,1,0,0,0,0],
        [1,1,1,1,0,0,0,0],
        [1,1,1,1,0,0,0,0],
        [1,1,1,1,0,0,0,0],
    ]
    root6 = s.construct(grid6)
    # 8x8 → 根节点必然 isLeaf=False（四个象限不全相同）
    assert root6.isLeaf == False
    # 第一行第三/四列的 1 与第一行第五/六列的 0 不同 → 内部节点
    print("✓ 测试6通过: 8×8 官方用例 → 内部根节点")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
递归。对每个区域 (r1, c1, r2, c2) 检查是否所有值相同：
    • 相同 → 叶节点 (isLeaf=True, val=该值)
    • 不相同 → 内部节点 (isLeaf=False, val 任意)，
      把区域四等分，对四个子区域递归。

四等分：
    ┌──────────────────────────────────────────────┐
    │  (r1, c1) ── cm ── (r1, c2)                  │
    │     │  TL    │    TR  │                       │
    │   rm ──────────────── (rm, ?)                │
    │     │  BL    │    BR  │                       │
    │  (r2, c1) ──────── (r2, c2)                  │
    └──────────────────────────────────────────────┘
    rm = (r1 + r2) // 2,  cm = (c1 + c2) // 2

    topLeft     = (r1,   c1,   rm, cm)
    topRight    = (r1,   cm+1, rm, c2)
    bottomLeft  = (rm+1, c1,   r2, cm)
    bottomRight = (rm+1, cm+1, r2, c2)

图示（官方 8×8 用例）：

    ┌────────────────────┬────────────────────┐
    │ 1 1 1 1 │ 0 0 0 0 │  ← 不同 (1 vs 0)  │
    │ 1 1 1 1 │ 0 0 0 0 │                    │
    ├─────────┼─────────┤                    │
    │ 1 1 1 1 │ 1 1 1 1 │  ← 又相同 (1)     │
    │ 1 1 1 1 │ 1 1 1 1 │                    │
    ├─────────┴─────────┤                    │
    │ 1 1 1 1 │ 0 0 0 0 │  ← 又不同 (1 vs 0) │
    │ 1 1 1 1 │ 0 0 0 0 │                    │
    │ 1 1 1 1 │ 0 0 0 0 │                    │
    │ 1 1 1 1 │ 0 0 0 0 │                    │
    └────────────────────┴────────────────────┘

    根节点（8×8）→ 内部节点，4 个子节点继续递归：
      • TL (4×4 全1)        → 叶 [1,1]
      • TR 上半 (2×4 全0)、下半 (2×4 全1) 不同 → 内部
      • BL (4×4 左全1右全0)  → 内部
      • BR (4×4 全0)        → 叶 [0,1]

时间复杂度：O(n² × log n)
    每个区域最多遍历一次所有格子,递归深度 O(log n)。
空间复杂度：O(log n) — 递归栈
"""

if __name__ == "__main__":
    test()