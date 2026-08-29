"""
LeetCode 133. 克隆图 (Clone Graph)

题目描述：
给你无向连通图中一个节点的引用，请你返回该图的深拷贝。
图中的每个节点都包含它的值 val 和其邻接表 neighbors。

示例：
输入：adjList = [[2,4],[1,3],[2,4],[1,3]]
输出：[[2,4],[1,3],[2,4],[1,3]]
"""

from typing import Optional


class Node:
    def __init__(self, val=0, neighbors=None):
        self.val = val
        self.neighbors = neighbors if neighbors is not None else []


class Solution:
    def cloneGraph(self, node: Optional['Node']) -> Optional['Node']:
        if not node:
            return None

        visited = {}

        def dfs(curr):
            if curr in visited:
                return visited[curr]

            clone = Node(curr.val)
            visited[curr] = clone

            for neighbor in curr.neighbors:
                clone.neighbors.append(dfs(neighbor))

            return clone

        return dfs(node)


def test():
    s = Solution()

    node1 = Node(1)
    node2 = Node(2)
    node3 = Node(3)
    node4 = Node(4)
    node1.neighbors = [node2, node4]
    node2.neighbors = [node1, node3]
    node3.neighbors = [node2, node4]
    node4.neighbors = [node1, node3]

    clone = s.cloneGraph(node1)
    assert clone.val == 1
    assert len(clone.neighbors) == 2
    assert clone != node1
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
DFS + 哈希表。用visited记录已克隆的节点，避免重复。

图示：

    1 — 2
    |   |
    4 — 3

    ┌─────────────────────────────────────────┐
    │  DFS克隆过程：                         │
    │  克隆1 → {1: clone1}                  │
    │  克隆2 → {1: clone1, 2: clone2}       │
    │  克隆3 → {..., 3: clone3}             │
    │  克隆4 → {..., 4: clone4}             │
    │                                          │
    │  建立邻居关系：                         │
    │  clone1.neighbors = [clone2, clone4]  │
    │  clone2.neighbors = [clone1, clone3]  │
    │  ...                                    │
    └─────────────────────────────────────────┘

时间复杂度：O(V + E)
空间复杂度：O(V)
"""

if __name__ == "__main__":
    test()
