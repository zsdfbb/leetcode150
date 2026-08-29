"""
LeetCode 101. 对称二叉树 (Symmetric Tree)

题目描述：
给你一个二叉树的根节点 root，检查它是否轴对称。

示例：
输入：root = [1,2,2,3,4,4,3]
输出：true
"""

from typing import Optional


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def isSymmetric(self, root: Optional[TreeNode]) -> bool:
        if not root:
            return True

        def is_mirror(t1, t2):
            if not t1 and not t2:
                return True
            if not t1 or not t2:
                return False
            return (t1.val == t2.val and
                    is_mirror(t1.left, t2.right) and
                    is_mirror(t1.right, t2.left))

        return is_mirror(root.left, root.right)


def test():
    s = Solution()

    root = TreeNode(1, TreeNode(2, TreeNode(3), TreeNode(4)),
                    TreeNode(2, TreeNode(4), TreeNode(3)))
    assert s.isSymmetric(root) == True
    print("✓ 测试1通过")

    root = TreeNode(1, TreeNode(2, None, TreeNode(3)),
                    TreeNode(2, None, TreeNode(3)))
    assert s.isSymmetric(root) == False
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
递归判断两棵树是否镜像对称。

图示：

    [1,2,2,3,4,4,3]

         1
        / \
       2   2
      / \ / \
     3  4 4  3

    ┌─────────────────────────────────────────┐
    │  比较: left=2 与 right=2 (镜像)        │
    │                                          │
    │  left.left (3) vs right.right (3) ✓    │
    │  left.right (4) vs right.left (4) ✓    │
    │                                          │
    │  结果: 对称                             │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)，h是树高
"""

if __name__ == "__main__":
    test()
