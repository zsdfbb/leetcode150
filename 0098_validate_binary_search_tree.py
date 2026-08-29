"""
LeetCode 98. 验证二叉搜索树 (Validate Binary Search Tree)

题目描述：
给你一个二叉树的根节点 root，判断其是否是一个有效的二叉搜索树。

示例：
输入：root = [2,1,3]
输出：true
"""

from typing import Optional


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def isValidBST(self, root: Optional[TreeNode]) -> bool:
        def validate(node, low, high):
            if not node:
                return True
            if node.val <= low or node.val >= high:
                return False
            return validate(node.left, low, node.val) and validate(node.right, node.val, high)

        return validate(root, float('-inf'), float('inf'))


def test():
    s = Solution()
    root = TreeNode(2, TreeNode(1), TreeNode(3))
    assert s.isValidBST(root) == True
    print("✓ 测试1通过")

    root = TreeNode(5, TreeNode(1), TreeNode(4, TreeNode(3), TreeNode(6)))
    assert s.isValidBST(root) == False
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
递归验证每个节点是否在有效范围内。

图示：

    [2, 1, 3]

         2
        / \
       1   3

    ┌─────────────────────────────────────────┐
    │  验证节点 2: 范围 (-∞, ∞) ✓           │
    │  验证节点 1: 范围 (-∞, 2) ✓           │
    │  验证节点 3: 范围 (2, ∞) ✓            │
    │  结果: true                             │
    └─────────────────────────────────────────┘

    反例:
         5
        / \
       1   4
          / \
         3   6

    ┌─────────────────────────────────────────┐
    │  节点 4: 范围 (5, ∞) ✓                │
    │  节点 3: 范围 (5, 4) ✗ (3<5不满足)   │
    │  结果: false                            │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
"""

if __name__ == "__main__":
    test()
