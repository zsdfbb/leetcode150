"""
LeetCode 199. 二叉树的右视图 (Binary Tree Right Side View)

题目描述：
给定一个二叉树的根节点 root，想象自己站在它的右侧，按照从顶部到底部的顺序，返回从右侧所能看到的节点值。

示例：
输入：root = [1,2,3,null,5,null,4]
输出：[1,3,4]
"""

from typing import Optional, List
from collections import deque


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def rightSideView(self, root: Optional[TreeNode]) -> List[int]:
        if not root:
            return []

        result = []
        queue = deque([root])

        while queue:
            level_size = len(queue)
            for i in range(level_size):
                node = queue.popleft()
                if i == level_size - 1:
                    result.append(node.val)
                if node.left:
                    queue.append(node.left)
                if node.right:
                    queue.append(node.right)

        return result


def test():
    s = Solution()
    root = TreeNode(1,
        TreeNode(2, None, TreeNode(5)),
        TreeNode(3, None, TreeNode(4)))
    assert s.rightSideView(root) == [1,3,4]
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
BFS层序遍历，每层最后一个节点加入结果。

图示：

         1          ← 从右边看
        / \              |
       2   3        ← 看到 1, 3, 4
        \   \
         5   4

    ┌─────────────────────────────────────────┐
    │  层1: [1] → 最后一个: 1               │
    │  层2: [2, 3] → 最后一个: 3            │
    │  层3: [5, 4] → 最后一个: 4            │
    │                                          │
    │  结果: [1, 3, 4]                        │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
