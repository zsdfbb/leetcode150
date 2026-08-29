"""
LeetCode 105. 从前序与中序遍历序列构造二叉树 (Construct Binary Tree from Preorder and Inorder Traversal)

题目描述：
给定两个整数数组 preorder 和 inorder，其中 preorder 是二叉树的前序遍历，inorder 是同一棵树的中序遍历。
请构造二叉树并返回其根节点。

示例：
输入：preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
输出：[3,9,20,null,null,15,7]
"""

from typing import Optional, List


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def buildTree(self, preorder: List[int], inorder: List[int]) -> Optional[TreeNode]:
        if not preorder or not inorder:
            return None

        root = TreeNode(preorder[0])
        mid = inorder.index(preorder[0])

        root.left = self.buildTree(preorder[1:mid+1], inorder[:mid])
        root.right = self.buildTree(preorder[mid+1:], inorder[mid+1:])

        return root


def preorder_traversal(root):
    if not root:
        return []
    return [root.val] + preorder_traversal(root.left) + preorder_traversal(root.right)


def test():
    s = Solution()
    root = s.buildTree([3,9,20,15,7], [9,3,15,20,7])
    assert preorder_traversal(root) == [3,9,20,15,7]
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
前序遍历第一个元素是根节点，在中序遍历中找到根的位置，左边是左子树，右边是右子树。

图示：

    preorder = [3, 9, 20, 15, 7]
    inorder =  [9, 3, 15, 20, 7]

    ┌─────────────────────────────────────────┐
    │  根 = 3 (preorder[0])                  │
    │  中序中 3 的位置 = 1                    │
    │                                          │
    │  左子树:                                │
    │    preorder = [9]                       │
    │    inorder = [9]                        │
    │    → 节点 9                             │
    │                                          │
    │  右子树:                                │
    │    preorder = [20, 15, 7]              │
    │    inorder = [15, 20, 7]               │
    │    → 根 20，左 15，右 7                │
    │                                          │
    │  构造结果:                              │
    │       3                                 │
    │      / \                                │
    │     9  20                               │
    │        / \                              │
    │       15  7                             │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
