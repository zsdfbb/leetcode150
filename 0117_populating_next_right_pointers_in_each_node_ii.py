"""
LeetCode 117. 填充每个节点的下一个右侧节点指针 II (Populating Next Right Pointers in Each Node II)

题目描述：
给定一个二叉树，填充它的每个 next 指针，让这个指针指向其下一个右侧节点。
如果找不到下一个右侧节点，则将 next 指针设置为 NULL。

示例：
输入：root = [1,2,3,4,5,null,7]
输出：[1,#,2,3,#,4,5,7,#]
"""

from typing import Optional
from collections import deque


class Node:
    def __init__(self, val=0, left=None, right=None, next=None):
        self.val = val
        self.left = left
        self.right = right
        self.next = next


class Solution:
    def connect(self, root: 'Node') -> 'Node':
        if not root:
            return None

        queue = deque([root])
        while queue:
            size = len(queue)
            prev = None
            for _ in range(size):
                node = queue.popleft()
                if prev:
                    prev.next = node
                prev = node
                if node.left:
                    queue.append(node.left)
                if node.right:
                    queue.append(node.right)

        return root


def test():
    s = Solution()
    root = Node(1, Node(2, Node(4), Node(5)), Node(3, None, Node(7)))
    s.connect(root)
    assert root.next is None
    assert root.left.next.val == 3
    assert root.left.left.next.val == 5
    assert root.left.right.next.val == 7
    print("✓ 测试通过!")


"""
===== 思路讲解 =====

层序遍历，每层节点用 next 指针连接。
"""

if __name__ == "__main__":
    test()
