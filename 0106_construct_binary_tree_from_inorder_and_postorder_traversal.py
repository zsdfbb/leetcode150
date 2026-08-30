"""
LeetCode 106. 从中序与后序遍历序列构造二叉树 (Construct Binary Tree from Inorder and Postorder Traversal)

题目描述：
给定两个整数数组 inorder 和 postorder ，其中 inorder 是二叉树的中序遍历，
postorder 是同一棵树的后序遍历，请你构造并返回这颗 二叉树 。

示例：
输入：inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]
输出：[3,9,20,null,null,15,7]
"""

from typing import List, Optional
from collections import deque


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def buildTree(self, inorder: List[int], postorder: List[int]) -> Optional[TreeNode]:
        if not inorder or not postorder:
            return None
        # 后序遍历的最后一个元素是根节点
        root_val = postorder[-1]
        root = TreeNode(root_val)
        # 在中序遍历中找到根节点的位置,分割左右子树
        mid = inorder.index(root_val)
        # 左子树:inorder[0:mid], postorder[0:mid]
        root.left = self.buildTree(inorder[:mid], postorder[:mid])
        # 右子树:inorder[mid+1:], postorder[mid:-1]
        root.right = self.buildTree(inorder[mid+1:], postorder[mid:-1])
        return root


def build_tree(arr: List[Optional[int]]) -> Optional[TreeNode]:
    if not arr or arr[0] is None:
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


def inorder_traverse(root):
    if not root:
        return []
    return inorder_traverse(root.left) + [root.val] + inorder_traverse(root.right)


def postorder_traverse(root):
    if not root:
        return []
    return postorder_traverse(root.left) + postorder_traverse(root.right) + [root.val]


def test():
    s = Solution()
    # 测试1: inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]
    root = s.buildTree([9, 3, 15, 20, 7], [9, 15, 7, 20, 3])
    assert inorder_traverse(root) == [9, 3, 15, 20, 7]
    assert postorder_traverse(root) == [9, 15, 7, 20, 3]
    print("✓ 测试1通过")
    # 测试2: 空树
    assert s.buildTree([], []) is None
    print("✓ 测试2通过")
    # 测试3: 单节点
    root2 = s.buildTree([1], [1])
    assert root2.val == 1
    assert root2.left is None
    assert root2.right is None
    print("✓ 测试3通过")
    # 测试4: 左斜树 inorder = [2,1], postorder = [2,1]
    root3 = s.buildTree([2, 1], [2, 1])
    assert root3.val == 1
    assert root3.left.val == 2
    assert root3.right is None
    print("✓ 测试4通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
后序遍历的最后一个元素一定是根节点。在中序遍历中找到该根节点的位置 mid，
则 mid 左侧是左子树的中序序列，mid 右侧是右子树的中序序列。
对应的后序序列也可以按长度切分:左子树取前 mid 个,右子树取中间部分(去掉末尾根)。

图示：

    inorder  = [9, 3, 15, 20, 7]
    postorder = [9, 15, 7, 20, 3]

              3       ← postorder[-1]
             / \
            9   20    ← inorder 中 3 的位置分割
               /  \
              15   7

    切分过程:
    ┌─────────────────────────────────────────┐
    │  postorder 末位 = 3 → 根                │
    │  inorder 中 3 的位置 mid = 1            │
    │                                          │
    │  左子树:                                  │
    │    inorder  = [9]                       │
    │    postorder = [9]                      │
    │  右子树:                                  │
    │    inorder  = [15, 20, 7]               │
    │    postorder = [15, 7, 20]              │
    │                                          │
    │  右子树继续:                              │
    │    postorder 末位 = 20 → 根             │
    │    inorder 中 20 位置 mid = 1            │
    │    左: inorder=[15], postorder=[15]    │
    │    右: inorder=[7], postorder=[7]      │
    └─────────────────────────────────────────┘

时间复杂度：O(n^2)（inorder.index 是 O(n)，递归 n 层）
空间复杂度：O(n^2)（切片创建新数组），可优化到 O(n) 用哈希表定位 mid
"""

if __name__ == "__main__":
    test()