"""
LeetCode 236. 二叉树的最近公共祖先 (Lowest Common Ancestor of a Binary Tree)

题目描述：
给定一个二叉树，找到该树中两个指定节点 p 和 q 的最近公共祖先。

示例：
输入：root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 1
输出：3
"""

from typing import Optional


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def lowestCommonAncestor(self, root: 'TreeNode', p: 'TreeNode', q: 'TreeNode') -> 'TreeNode':
        if not root or root == p or root == q:
            return root

        left = self.lowestCommonAncestor(root.left, p, q)
        right = self.lowestCommonAncestor(root.right, p, q)

        if left and right:
            return root
        return left if left else right


def test():
    s = Solution()
    root = TreeNode(3,
        TreeNode(5, TreeNode(6), TreeNode(2, TreeNode(7), TreeNode(4))),
        TreeNode(1, TreeNode(0), TreeNode(8)))
    p = root.left  # 5
    q = root.right  # 1
    assert s.lowestCommonAncestor(root, p, q).val == 3
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
递归。如果当前节点是 p 或 q，返回当前节点。如果左右子树各找到一个，当前节点就是 LCA。

图示：

         3
        / \
       5   1
      / \ / \
     6  2 0  8
       / \
      7   4

    ┌─────────────────────────────────────────┐
    │  找 p=5, q=1 的 LCA:                   │
    │                                          │
    │  在节点 3:                              │
    │  左子树找到 5                           │
    │  右子树找到 1                           │
    │  两侧都找到 → LCA = 3                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
"""

if __name__ == "__main__":
    test()
