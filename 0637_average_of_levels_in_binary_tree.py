"""
LeetCode 637. 二叉树的层平均值 (Average of Levels in Binary Tree)

题目描述：
给定一个非空二叉树的根节点 root ,以数组的形式返回每一层节点的平均值。
与实际答案相差 10^-5 以内的答案可以被接受。

示例：
输入：root = [3,9,20,null,null,15,7]
输出：[3.00000,14.50000,11.00000]
解释：第 0 层的平均值是 3,第 1 层是 (9 + 20) / 2 = 14.5,第 2 层是 (15 + 7) / 2 = 11
"""

from typing import List, Optional
from collections import deque


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def averageOfLevels(self, root: Optional[TreeNode]) -> List[float]:
        if not root:
            return []
        result = []
        queue = deque([root])
        while queue:
            level_sum = 0
            level_count = len(queue)
            for _ in range(level_count):
                node = queue.popleft()
                level_sum += node.val
                if node.left:
                    queue.append(node.left)
                if node.right:
                    queue.append(node.right)
            result.append(level_sum / level_count)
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
    res = s.averageOfLevels(root)
    assert abs(res[0] - 3.0) < 1e-5
    assert abs(res[1] - 14.5) < 1e-5
    assert abs(res[2] - 11.0) < 1e-5
    print("✓ 测试1通过")
    assert s.averageOfLevels(None) == []
    print("✓ 测试2通过")
    root2 = build_tree([2147483647, 2147483647, 2147483647])
    res2 = s.averageOfLevels(root2)
    assert abs(res2[0] - 2147483647.0) < 1e-5
    assert abs(res2[1] - 2147483647.0) < 1e-5
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
BFS 层序遍历。在处理每一层时,用 level_sum 累加该层所有节点的值,
再除以该层节点数 level_count（即当前队列长度）,即得该层平均值。

图示：

         3
        / \
       9  20
          / \
         15  7

    ┌─────────────────────────────────────────┐
    │  初始: queue = [3]                      │
    │                                          │
    │  第 0 层:                                │
    │    level_sum = 3, count = 1            │
    │    avg = 3 / 1 = 3.0                   │
    │    入队: 9, 20                          │
    │                                          │
    │  第 1 层:                                │
    │    level_sum = 9 + 20 = 29, count = 2  │
    │    avg = 29 / 2 = 14.5                 │
    │    入队: 15, 7                          │
    │                                          │
    │  第 2 层:                                │
    │    level_sum = 15 + 7 = 22, count = 2  │
    │    avg = 22 / 2 = 11.0                 │
    └─────────────────────────────────────────┘

    结果: [3.0, 14.5, 11.0]

时间复杂度：O(n)
空间复杂度：O(m),m 是某一层最大节点数(队列最大长度)
"""

if __name__ == "__main__":
    test()