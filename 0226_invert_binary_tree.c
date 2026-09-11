/*
LeetCode 226. 翻转二叉树 (Invert Binary Tree)

题目描述：
给你一棵二叉树的根节点 root，翻转这棵二叉树，并返回其根节点。

示例：
输入：root = [4,2,7,1,3,6,9]
输出：[4,7,2,9,6,3,1]
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

struct TreeNode* invertTree(struct TreeNode* root) {
    if (!root) return NULL;

    struct TreeNode *tmp = root->left;
    root->left = root->right;
    root->right = tmp;

    invertTree(root->left);
    invertTree(root->right);

    return root;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 建树: root = [4,2,7,1,3,6,9], 用栈上节点直接构造 */
    struct TreeNode n1 = {1, NULL, NULL};
    struct TreeNode n3 = {3, NULL, NULL};
    struct TreeNode n2 = {2, &n1, &n3};
    struct TreeNode n6 = {6, NULL, NULL};
    struct TreeNode n9 = {9, NULL, NULL};
    struct TreeNode n7 = {7, &n6, &n9};
    struct TreeNode n4 = {4, &n2, &n7};

    struct TreeNode *root = invertTree(&n4);
    CHECK(root->val == 4);
    CHECK(root->left->val == 7);
    CHECK(root->right->val == 2);
    printf("✓ 测试通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
递归交换每个节点的左右子树。

图示：

    原始:           翻转后:
       4               4
      / \             / \
     2   7           7   2
    / \ / \         / \ / \
   1  3 6  9       9  6 3  1

    ┌─────────────────────────────────────────┐
    │  交换 root.left 和 root.right          │
    │  递归处理子树                           │
    │                                          │
    │  步骤:                                  │
    │  1. 交换 4 的左右 → (7, 2)            │
    │  2. 交换 7 的左右 → (9, 6)            │
    │  3. 交换 2 的左右 → (3, 1)            │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
*/