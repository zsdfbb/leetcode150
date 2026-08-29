"""
LeetCode 114. 二叉树展开为链表 (Flatten Binary Tree to Linked List)

题目描述：
给你二叉树的根结点 root，请你将它展开为一个单链表：
展开后的单链表应该与二叉树的前序遍历顺序相同，使用 right 子节点指针指向下一个节点。

示例：
输入：root = [1,2,5,3,4,null,6]
输出：[1,null,2,null,3,null,4,null,5,null,6]
"""

from typing import Optional


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def flatten(self, root: Optional[TreeNode]) -> None:
        curr = root
        while curr:
            if curr.left:
                predecessor = curr.left
                while predecessor.right:
                    predecessor = predecessor.right
                predecessor.right = curr.right
                curr.right = curr.left
                curr.left = None
            curr = curr.right


def to_list(head):
    result = []
    while head:
        result.append(head.val)
        head = head.right
    return result


def test():
    s = Solution()
    root = TreeNode(1,
        TreeNode(2, TreeNode(3), TreeNode(4)),
        TreeNode(5, None, TreeNode(6)))
    s.flatten(root)
    assert to_list(root) == [1,2,3,4,5,6]
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
将左子树插入到右子树位置，将原右子树接到左子树的最右节点。

图示：

    原始:         展开后:
       1              1
      / \              \
     2   5      →       2
    / \   \              \
   3   4   6              3
                           \
                            4
                             \
                              5
                               \
                                6

    ┌─────────────────────────────────────────┐
    │  步骤1: 找到 2 的最右节点 4            │
    │  4.right = 5 (原右子树)                │
    │                                          │
    │  步骤2: 1.right = 2, 1.left = None    │
    │                                          │
    │  步骤3: 2 的左子树处理完毕            │
    │  继续处理 3, 4, 5, 6                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
