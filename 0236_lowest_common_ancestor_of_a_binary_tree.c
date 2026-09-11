/*
LeetCode 236. 二叉树的最近公共祖先 (Lowest Common Ancestor of a Binary Tree)

题目描述：
给定一个二叉树，找到该树中两个指定节点 p 和 q 的最近公共祖先。

示例：
输入: root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 1
输出: 3
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

struct TreeNode* lowestCommonAncestor(struct TreeNode* root, struct TreeNode* p, struct TreeNode* q) {
    if (!root || root == p || root == q) return root;

    struct TreeNode *left = lowestCommonAncestor(root->left, p, q);
    struct TreeNode *right = lowestCommonAncestor(root->right, p, q);

    if (left && right) return root;
    return left ? left : right;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 建树: root = [3,5,1,6,2,0,8,null,null,7,4], 用栈上节点直接构造 */
    struct TreeNode n7 = {7, NULL, NULL};
    struct TreeNode n4 = {4, NULL, NULL};
    struct TreeNode n2 = {2, &n7, &n4};
    struct TreeNode n6 = {6, NULL, NULL};
    struct TreeNode n5 = {5, &n6, &n2};
    struct TreeNode n0 = {0, NULL, NULL};
    struct TreeNode n8 = {8, NULL, NULL};
    struct TreeNode n1 = {1, &n0, &n8};
    struct TreeNode n3 = {3, &n5, &n1};

    struct TreeNode *p = &n5;  /* 5 */
    struct TreeNode *q = &n1;  /* 1 */
    CHECK(lowestCommonAncestor(&n3, p, q)->val == 3);
    printf("✓ 测试1通过: LCA(5,1) == 3\n");

    /* 测试2: LCA(6,4) == 5 (p 是另一个节点的父节点) */
    struct TreeNode *p2 = &n6;  /* 6 */
    struct TreeNode *q2 = &n4;  /* 4 */
    CHECK(lowestCommonAncestor(&n3, p2, q2)->val == 5);
    printf("✓ 测试2通过: LCA(6,4) == 5\n");

    /* 测试3: LCA(5,4) == 5 (p 自身就是祖先) */
    struct TreeNode *q3 = &n4;  /* 4 */
    CHECK(lowestCommonAncestor(&n3, p, q3)->val == 5);
    printf("✓ 测试3通过: LCA(5,4) == 5\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
递归。如果当前节点是 p 或 q，返回当前节点。如果左右子树各找到一个，当前节点就是 LCA。

图示：

         3
        / \
       5   1
      / \ / \
     6  2 0  8
       / \
      7   4

    ┌─────────────────────────────────────────┐
    │  找 p=5, q=1 的 LCA:                   │
    │                                          │
    │  在节点 3:                              │
    │  左子树找到 5                           │
    │  右子树找到 1                           │
    │  两侧都找到 → LCA = 3                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
*/