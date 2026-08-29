"""
LeetCode 337. 打家劫舍 III (House Robber III)

题目描述：
小偷又发现了一个新的可行窃的地区。这个地区只有一处入口，树形结构。
如果两个直接相连的房子在同一天晚上被打劫，房屋将自动报警。
给定二叉树的根节点 root，返回在不触动警报的情况下，小偷一晚能够盗取的最高金额。

示例：
输入：root = [3,2,3,null,3,null,1]
输出：7
"""

from typing import Optional


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def rob(self, root: Optional[TreeNode]) -> int:
        def dfs(node):
            if not node:
                return (0, 0)

            left = dfs(node.left)
            right = dfs(node.right)

            rob = node.val + left[1] + right[1]
            skip = max(left) + max(right)

            return (rob, skip)

        return max(dfs(root))


def test():
    s = Solution()
    root = TreeNode(3,
        TreeNode(2, None, TreeNode(3)),
        TreeNode(3, None, TreeNode(1)))
    assert s.rob(root) == 7
    print("✓ 测试1通过")

    root = TreeNode(3,
        TreeNode(4, TreeNode(1), TreeNode(3)),
        TreeNode(5, None, TreeNode(1)))
    assert s.rob(root) == 9
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
后序遍历，每个节点返回 (偷, 不偷) 两种状态的最大值。

图示：

         3
        / \
       4   5
      / \   \
     1   3   1

    ┌─────────────────────────────────────────┐
    │  叶子节点:                              │
    │  节点1: (1, 0)                         │
    │  节点3: (3, 0)                         │
    │  节点1: (1, 0)                         │
    │                                          │
    │  节点4:                                │
    │  rob = 4 + 0 + 0 = 4                  │
    │  skip = max(1,0) + max(3,0) = 4       │
    │  → (4, 4)                              │
    │                                          │
    │  节点5:                                │
    │  rob = 5 + 0 + 0 = 5                  │
    │  skip = 0 + max(1,0) = 1              │
    │  → (5, 1)                              │
    │                                          │
    │  根节点3:                              │
    │  rob = 3 + 4 + 1 = 8                  │
    │  skip = max(4,4) + max(5,1) = 9       │
    │  → (8, 9)                              │
    │                                          │
    │  结果: max(8, 9) = 9                   │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
"""

if __name__ == "__main__":
    test()
