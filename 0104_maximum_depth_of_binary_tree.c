/*
LeetCode 104. 二叉树的最大深度 (Maximum Depth of Binary Tree)

题目描述：
给定一个二叉树 root，返回其最大深度。最大深度是从根节点到最远叶子节点的最长路径上的节点数。

示例：
输入: root = [3,9,20,null,null,15,7]
输出: 3
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

int maxDepth(struct TreeNode* root) {
    if (!root) return 0;
    int l = maxDepth(root->left);
    int r = maxDepth(root->right);
    return (l > r ? l : r) + 1;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 建树: root = [3,9,20,null,null,15,7], 用栈上节点直接构造 */
    struct TreeNode n7 = {7, NULL, NULL};
    struct TreeNode n15 = {15, NULL, NULL};
    struct TreeNode n20 = {20, &n15, &n7};
    struct TreeNode n9 = {9, NULL, NULL};
    struct TreeNode n3 = {3, &n9, &n20};

    CHECK(maxDepth(&n3) == 3);
    printf("✓ 测试1通过\n");

    CHECK(maxDepth(NULL) == 0);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
递归，深度 = 1 + max(左子树深度, 右子树深度)

图示：

         3
        / \
       9  20
          / \
         15  7

    ┌─────────────────────────────────────────┐
    │  depth(3) = 1 + max(depth(9), depth(20))│
    │  depth(9) = 1 + max(0, 0) = 1          │
    │  depth(20) = 1 + max(depth(15), depth(7))│
    │  depth(15) = 1                          │
    │  depth(7) = 1                           │
    │  depth(20) = 2                          │
    │  depth(3) = 3                           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)，h是树高
*/