"""
LeetCode 100. 相同的树 (Same Tree)

题目描述：
给你两棵二叉树的根节点 p 和 q，编写一个函数来检验这两棵树是否相同。
如果两个树在结构相同，并且节点具有相同的值，则认为它们是相同的。

示例：
输入：p = [1,2,3], q = [1,2,3]
输出：true
"""

from typing import Optional, List
from collections import deque


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def isSameTree(self, p: Optional[TreeNode], q: Optional[TreeNode]) -> bool:
        if not p and not q:
            return True
        if not p or not q:
            return False
        return (p.val == q.val and
                self.isSameTree(p.left, q.left) and
                self.isSameTree(p.right, q.right))


def build_tree(arr: List[int]) -> Optional[TreeNode]:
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

    # 测试1
    p = build_tree([1, 2, 3])
    q = build_tree([1, 2, 3])
    assert s.isSameTree(p, q) == True
    print("✓ 测试1通过: 相同树")

    # 测试2
    p = build_tree([1, 2])
    q = build_tree([1, None, 2])
    assert s.isSameTree(p, q) == False
    print("✓ 测试2通过: 不同结构")

    # 测试3
    p = build_tree([1, 2, 1])
    q = build_tree([1, 1, 2])
    assert s.isSameTree(p, q) == False
    print("✓ 测试3通过: 不同值")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
递归比较。两个树相同当且仅当：根节点值相同，且左右子树分别相同。

图示：

    p:     1        q:     1
          / \             / \
         2   3           2   3

    ┌─────────────────────────────────────────┐
    │  比较 p.val=1 和 q.val=1 → 相同        │
    │                                          │
    │  比较 p.left(2) 和 q.left(2)           │
    │  比较 p.right(3) 和 q.right(3)         │
    │                                          │
    │  所有节点都相同 → True                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
"""

if __name__ == "__main__":
    test()
