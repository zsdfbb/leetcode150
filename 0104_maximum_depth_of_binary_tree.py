"""
LeetCode 104. 二叉树的最大深度 (Maximum Depth of Binary Tree)

题目描述：
给定一个二叉树 root，返回其最大深度。最大深度是从根节点到最远叶子节点的最长路径上的节点数。

示例：
输入：root = [3,9,20,null,null,15,7]
输出：3
"""

from typing import Optional


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def maxDepth(self, root: Optional[TreeNode]) -> int:
        if not root:
            return 0
        return 1 + max(self.maxDepth(root.left), self.maxDepth(root.right))


def test():
    s = Solution()
    root = TreeNode(3, TreeNode(9), TreeNode(20, TreeNode(15), TreeNode(7)))
    assert s.maxDepth(root) == 3
    print("✓ 测试1通过")
    assert s.maxDepth(None) == 0
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
递归，深度 = 1 + max(左子树深度, 右子树深度)

图示：

         3
        / \
       9  20
          / \
         15  7

    ┌─────────────────────────────────────────┐
    │  depth(3) = 1 + max(depth(9), depth(20))│
    │  depth(9) = 1 + max(0, 0) = 1          │
    │  depth(20) = 1 + max(depth(15), depth(7))│
    │  depth(15) = 1                          │
    │  depth(7) = 1                           │
    │  depth(20) = 2                          │
    │  depth(3) = 3                           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)，h是树高
"""

if __name__ == "__main__":
    test()
