"""
LeetCode 530. 二叉搜索树的最小绝对差 (Minimum Absolute Difference in BST)

题目描述：
给你一个二叉搜索树的根节点 root，返回树中任意两不同节点值之间的最小差值。

示例：
输入：root = [4,2,6,1,3]
输出：1
"""

from typing import Optional
from collections import deque


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def getMinimumDifference(self, root: Optional[TreeNode]) -> int:
        self.prev = None
        self.min_diff = float('inf')

        def inorder(node):
            if not node:
                return
            inorder(node.left)
            if self.prev is not None:
                self.min_diff = min(self.min_diff, node.val - self.prev)
            self.prev = node.val
            inorder(node.right)

        inorder(root)
        return self.min_diff


def build_tree(arr):
    if not arr:
        return None
    root = TreeNode(arr[0])
    queue = deque([root])
    i = 1
    while queue and i < len(arr):
        node = queue.popleft()
        if i < len(arr) and arr[i] is not None:
            node.left = TreeNode(arr[i])
            queue.append(node.left)
        i += 1
        if i < len(arr) and arr[i] is not None:
            node.right = TreeNode(arr[i])
            queue.append(node.right)
        i += 1
    return root


def test():
    s = Solution()
    assert s.getMinimumDifference(build_tree([4, 2, 6, 1, 3])) == 1
    print("✓ 测试1通过")
    assert s.getMinimumDifference(build_tree([1, 0, 48, None, None, 12, 49])) == 1
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

中序遍历BST，相邻节点差值的最小值即为答案。
"""

if __name__ == "__main__":
    test()
