"""
LeetCode 226. 翻转二叉树 (Invert Binary Tree)

题目描述：
给你一棵二叉树的根节点 root，翻转这棵二叉树，并返回其根节点。

示例：
输入：root = [4,2,7,1,3,6,9]
输出：[4,7,2,9,6,3,1]
"""

from typing import Optional


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def invertTree(self, root: Optional[TreeNode]) -> Optional[TreeNode]:
        if not root:
            return None

        root.left, root.right = root.right, root.left
        self.invertTree(root.left)
        self.invertTree(root.right)

        return root


def test():
    s = Solution()
    root = TreeNode(4, TreeNode(2, TreeNode(1), TreeNode(3)),
                    TreeNode(7, TreeNode(6), TreeNode(9)))
    result = s.invertTree(root)
    assert result.val == 4
    assert result.left.val == 7
    assert result.right.val == 2
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
递归交换每个节点的左右子树。

图示：

    原始:           翻转后:
       4               4
      / \             / \
     2   7           7   2
    / \ / \         / \ / \
   1  3 6  9       9  6 3  1

    ┌─────────────────────────────────────────┐
    │  交换 root.left 和 root.right          │
    │  递归处理子树                           │
    │                                          │
    │  步骤:                                  │
    │  1. 交换 4 的左右 → (7, 2)            │
    │  2. 交换 7 的左右 → (9, 6)            │
    │  3. 交换 2 的左右 → (3, 1)            │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
"""

if __name__ == "__main__":
    test()
