"""
LeetCode 173. 二叉搜索树迭代器 (Binary Search Tree Iterator)

题目描述：
实现一个二叉搜索树迭代器类 BSTIterator，表示一个按中序遍历二叉搜索树的迭代器。
BSTIterator(TreeNode root) 初始化 BSTIterator 类的一个对象，BST 的根节点 root 作为类的成员变量给出。
int next() 返回BST中下一个最小的数。
boolean hasNext() 如果向树中遍历还有元素，则返回 true。

示例：
输入：root = [7,3,15,null,9,20]
输出：[3,7,9,15,20]
"""

from typing import Optional
from collections import deque


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class BSTIterator:
    def __init__(self, root: Optional[TreeNode]):
        self.stack = []
        self._leftmost_inorder(root)

    def _leftmost_inorder(self, node):
        while node:
            self.stack.append(node)
            node = node.left

    def next(self) -> int:
        top_node = self.stack.pop()
        if top_node.right:
            self._leftmost_inorder(top_node.right)
        return top_node.val

    def hasNext(self) -> bool:
        return len(self.stack) > 0


def build_tree(arr):
    if not arr or arr[0] is None:
        return None
    root = TreeNode(arr[0])
    queue = deque([root])
    i = 1
    while queue and i < len(arr):
        node = queue.popleft()
        if i < len(arr):
            if arr[i] is not None:
                node.left = TreeNode(arr[i])
                queue.append(node.left)
            i += 1
        if i < len(arr):
            if arr[i] is not None:
                node.right = TreeNode(arr[i])
                queue.append(node.right)
            i += 1
    return root


def test():
    root = TreeNode(7,
        TreeNode(3, None, TreeNode(9)),
        TreeNode(15, None, TreeNode(20)))
    iterator = BSTIterator(root)
    result = []
    while iterator.hasNext():
        result.append(iterator.next())
    assert result == [3, 9, 7, 15, 20]
    print("✓ 测试通过!")


"""
===== 思路讲解 =====

使用栈模拟中序遍历，每次弹出一个节点后将其右子树的最左路径入栈。
"""

if __name__ == "__main__":
    test()
