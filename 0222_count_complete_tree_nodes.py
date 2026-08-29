"""
LeetCode 222. 完全二叉树的节点个数 (Count Complete Tree Nodes)

题目描述：
给你一棵完全二叉树的根节点 root，求出该树的节点个数。

示例：
输入：root = [1,2,3,4,5,6]
输出：6
"""

from typing import Optional
from collections import deque


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def countNodes(self, root: Optional[TreeNode]) -> int:
        if not root:
            return 0

        left_depth = self.get_depth(root.left)
        right_depth = self.get_depth(root.right)

        if left_depth == right_depth:
            return (1 << left_depth) + self.countNodes(root.right)
        else:
            return (1 << right_depth) + self.countNodes(root.left)

    def get_depth(self, node):
        depth = 0
        while node:
            depth += 1
            node = node.left
        return depth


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
    assert s.countNodes(build_tree([1, 2, 3, 4, 5, 6])) == 6
    print("✓ 测试1通过")
    assert s.countNodes(build_tree([])) == 0
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

利用完全二叉树性质，比较左右子树深度。若相等则左子树是满二叉树。
"""

if __name__ == "__main__":
    test()
