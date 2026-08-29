"""
LeetCode 230. 二叉搜索树中第K小的元素 (Kth Smallest Element in a BST)

题目描述：
给定一个二叉搜索树的根节点 root 和一个整 k，请设计一个算法查找其中第 k 小的元素。

示例：
输入：root = [3,1,4,null,2], k = 1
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
    def kthSmallest(self, root: Optional[TreeNode], k: int) -> int:
        stack = []
        current = root

        while stack or current:
            while current:
                stack.append(current)
                current = current.left
            current = stack.pop()
            k -= 1
            if k == 0:
                return current.val
            current = current.right

        return -1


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
    assert s.kthSmallest(build_tree([3, 1, 4, None, 2]), 1) == 1
    print("✓ 测试1通过")
    assert s.kthSmallest(build_tree([5, 3, 6, 2, 4, None, None, 1]), 3) == 3
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

中序遍历BST得到有序序列，返回第k个元素。
"""

if __name__ == "__main__":
    test()
