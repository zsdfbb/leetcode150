"""
LeetCode 112. 路径总和 (Path Sum)

题目描述：
给你二叉树的根节点 root 和一个表示目标和的整数 targetSum。
判断该树中是否存在根节点到叶子节点的路径，这条路径上所有节点值相加等于目标和 targetSum。

示例：
输入：root = [5,4,8,11,null,13,4,7,2,null,null,null,1], targetSum = 22
输出：true
"""

from typing import Optional


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def hasPathSum(self, root: Optional[TreeNode], targetSum: int) -> bool:
        if not root:
            return False

        if not root.left and not root.right:
            return root.val == targetSum

        remaining = targetSum - root.val
        return (self.hasPathSum(root.left, remaining) or
                self.hasPathSum(root.right, remaining))


def test():
    s = Solution()
    root = TreeNode(5,
        TreeNode(4, TreeNode(11, TreeNode(7), TreeNode(2))),
        TreeNode(8, TreeNode(13), TreeNode(4, None, TreeNode(1))))
    assert s.hasPathSum(root, 22) == True
    print("✓ 测试1通过")

    root = TreeNode(1, TreeNode(2), TreeNode(3))
    assert s.hasPathSum(root, 5) == False
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
递归，每次减去当前节点值，到达叶子时判断剩余值是否为0。

图示：

         5
        / \
       4   8
      /   / \
     11  13  4
    /  \      \
   7    2      1

    ┌─────────────────────────────────────────┐
    │  路径: 5→4→11→2                        │
    │  5+4+11+2 = 22 ✓                       │
    │                                          │
    │  递归过程：                             │
    │  22-5=17, 17-4=13, 13-11=2, 2-2=0     │
    │  到达叶子，剩余0，返回True             │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
"""

if __name__ == "__main__":
    test()
