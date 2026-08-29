"""
LeetCode 102. 二叉树的层序遍历 (Binary Tree Level Order Traversal)

题目描述：
给你二叉树的根节点 root，返回其节点值的层序遍历。即从左到右，逐层遍历。

示例：
输入：root = [3,9,20,null,null,15,7]
输出：[[3],[9,20],[15,7]]
"""

from typing import Optional, List
from collections import deque


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def levelOrder(self, root: Optional[TreeNode]) -> List[List[int]]:
        if not root:
            return []

        result = []
        queue = deque([root])

        while queue:
            level = []
            for _ in range(len(queue)):
                node = queue.popleft()
                level.append(node.val)
                if node.left:
                    queue.append(node.left)
                if node.right:
                    queue.append(node.right)
            result.append(level)

        return result


def test():
    s = Solution()
    root = TreeNode(3, TreeNode(9), TreeNode(20, TreeNode(15), TreeNode(7)))
    assert s.levelOrder(root) == [[3],[9,20],[15,7]]
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
BFS，用队列逐层遍历。

图示：

         3
        / \
       9  20
          / \
         15  7

    ┌─────────────────────────────────────────┐
    │  层1: [3]                              │
    │  层2: [9, 20]                          │
    │  层3: [15, 7]                          │
    │                                          │
    │  结果: [[3],[9,20],[15,7]]             │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
