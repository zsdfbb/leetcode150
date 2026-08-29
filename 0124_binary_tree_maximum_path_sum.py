"""
LeetCode 124. 二叉树中的最大路径和 (Binary Tree Maximum Path Sum)

题目描述：
给你一个二叉树的根节点 root，返回其最大路径和。
路径被定义为一条从树中任意节点出发，沿父节点-子节点连接，达到任意节点的序列。

示例：
输入：root = [1,2,3]
输出：6
"""

from typing import Optional
from collections import deque
import math


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def maxPathSum(self, root: Optional[TreeNode]) -> int:
        self.max_sum = float('-inf')

        def dfs(node):
            if not node:
                return 0
            left = max(dfs(node.left), 0)
            right = max(dfs(node.right), 0)
            self.max_sum = max(self.max_sum, node.val + left + right)
            return node.val + max(left, right)

        dfs(root)
        return self.max_sum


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
    assert s.maxPathSum(build_tree([1, 2, 3])) == 6
    print("✓ 测试1通过")
    assert s.maxPathSum(build_tree([-10, 9, 20, None, None, 15, 7])) == 42
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

DFS 返回以当前节点为端点的最大路径和，同时更新全局最大路径和。
"""

if __name__ == "__main__":
    test()
