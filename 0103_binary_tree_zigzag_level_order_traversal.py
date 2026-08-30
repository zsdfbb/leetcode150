"""
LeetCode 103. 二叉树的锯齿形层序遍历 (Binary Tree Zigzag Level Order Traversal)

题目描述：
给定一个二叉树，返回其节点值的锯齿形层序遍历。（即先从左往右，再从右往左进行下一层遍历，以此类推，层与层之间交替进行）。

示例：
输入：root = [3,9,20,null,null,15,7]
输出：[[3],[20,9],[15,7]]
"""

from typing import List, Optional
from collections import deque


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def zigzagLevelOrder(self, root: Optional[TreeNode]) -> List[List[int]]:
        if not root:
            return []
        result = []
        queue = deque([root])
        left_to_right = True
        while queue:
            level = []
            for _ in range(len(queue)):
                node = queue.popleft()
                level.append(node.val)
                if node.left:
                    queue.append(node.left)
                if node.right:
                    queue.append(node.right)
            if not left_to_right:
                level.reverse()
            result.append(level)
            left_to_right = not left_to_right
        return result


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


def test():
    s = Solution()
    root = build_tree([3, 9, 20, None, None, 15, 7])
    assert s.zigzagLevelOrder(root) == [[3], [20, 9], [15, 7]]
    print("✓ 测试1通过")
    assert s.zigzagLevelOrder(None) == []
    print("✓ 测试2通过")
    root2 = build_tree([1, 2, 3, 4, None, None, 5])
    assert s.zigzagLevelOrder(root2) == [[1], [3, 2], [4, 5]]
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
BFS 层序遍历，收集每一层的节点值。偶数层（0,2,4...）从左到右，
奇数层（1,3,5...）从右到左。使用 left_to_right 标志位切换方向。

图示：

         3
        / \
       9  20
          / \
         15  7

    ┌─────────────────────────────────────────┐
    │  第 0 层（左→右）：[3]                  │
    │  第 1 层（右→左）：[20, 9]              │
    │  第 2 层（左→右）：[15, 7]              │
    └─────────────────────────────────────────┘

    反转处理：
    ┌─────────────────────────────────────────┐
    │  3 的左子=9，右子=20                   │
    │  BFS 按左→右遍历，第 1 层收集 = [9,20] │
    │  锯齿形要求第 1 层（右→左）输出 [20,9] │
    │  → 需要反转                            │
    │                                          │
    │  第 2 层：20 的左子=15，右子=7         │
    │  BFS 收集 = [15,7]                     │
    │  锯齿形第 2 层（左→右）输出 [15,7]     │
    │  → 无需反转                            │
    │                                          │
    │  结论：偶数层保持，奇数层反转           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()