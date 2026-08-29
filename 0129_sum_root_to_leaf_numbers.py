"""
LeetCode 129. 求根节点到叶节点数字之和 (Sum Root to Leaf Numbers)

题目描述：
给你一个二叉树的根节点 root，树中每个节点都存放有一个 0 到 9 之间的数字。
每条从根节点到叶节点的路径都代表一个数字，计算所有路径表示的数字之和。

示例：
输入：root = [1,2,3]
输出：25
解释：从根到叶子的路径 1->2 代表数字 12，1->3 代表数字 13。
     12 + 13 = 25
"""

from typing import Optional, List
from collections import deque


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def sumNumbers(self, root: Optional[TreeNode]) -> int:
        def dfs(node: TreeNode, current: int) -> int:
            if not node:
                return 0

            current = current * 10 + node.val

            if not node.left and not node.right:
                return current

            return dfs(node.left, current) + dfs(node.right, current)

        return dfs(root, 0)


def build_tree(arr: List[int]) -> Optional[TreeNode]:
    if not arr:
        return None
    root = TreeNode(arr[0])
    queue = deque([root])
    i = 1
    while queue and i < len(arr):
        node = queue.popleft()
        if i < len(arr) and arr[i] is not None:
            node.left = TreeNode(arr[i])
            queue.append(node.left)
        i += 1
        if i < len(arr) and arr[i] is not None:
            node.right = TreeNode(arr[i])
            queue.append(node.right)
        i += 1
    return root


def test():
    s = Solution()

    # 测试1
    root = build_tree([1, 2, 3])
    assert s.sumNumbers(root) == 25
    print("✓ 测试1通过: 12+13=25")

    # 测试2
    root = build_tree([4, 9, 0, 5, 1])
    assert s.sumNumbers(root) == 1026
    print("✓ 测试2通过: 495+491+40=1026")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
深度优先搜索，每到一个节点更新当前路径表示的数字。

图示：

    root =    4
            /   \
           9     0
          / \
         5   1

    ┌─────────────────────────────────────────┐
    │  路径 4→9→5: 数字 495                   │
    │  路径 4→9→1: 数字 491                   │
    │  路径 4→0:   数字 40                    │
    │                                          │
    │  总和 = 495 + 491 + 40 = 1026           │
    └─────────────────────────────────────────┘

    DFS 过程：
    ┌─────────────────────────────────────────┐
    │  dfs(4, 0):                             │
    │    current = 0*10+4 = 4                 │
    │                                          │
    │    dfs(9, 4):                           │
    │      current = 4*10+9 = 49              │
    │                                          │
    │      dfs(5, 49):                        │
    │        current = 49*10+5 = 495          │
    │        叶子，返回 495                   │
    │                                          │
    │      dfs(1, 49):                        │
    │        current = 49*10+1 = 491          │
    │        叶子，返回 491                   │
    │                                          │
    │    dfs(0, 4):                           │
    │      current = 4*10+0 = 40              │
    │      叶子，返回 40                      │
    │                                          │
    │  总和 = 495 + 491 + 40 = 1026          │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
"""

if __name__ == "__main__":
    test()
