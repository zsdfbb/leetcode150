/*
LeetCode 98. 验证二叉搜索树 (Validate Binary Search Tree)

题目描述：
给你一个二叉树的根节点 root，判断其是否是一个有效的二叉搜索树。

示例：
输入：root = [2,1,3]
输出：true
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

static bool validate(struct TreeNode *node, long low, long high) {
    if (!node) return true;
    if (node->val <= low || node->val >= high) return false;
    return validate(node->left, low, node->val) && validate(node->right, node->val, high);
}

bool isValidBST(struct TreeNode* root) {
    return validate(root, LONG_MIN, LONG_MAX);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* root = [2,1,3] */
    struct TreeNode n1 = {1, NULL, NULL};
    struct TreeNode n3 = {3, NULL, NULL};
    struct TreeNode n2 = {2, &n1, &n3};
    CHECK(isValidBST(&n2) == true);
    printf("✓ 测试1通过: [2,1,3] -> true\n");

    /* root = [5,1,4,null,null,3,6] */
    struct TreeNode t3 = {3, NULL, NULL};
    struct TreeNode t6 = {6, NULL, NULL};
    struct TreeNode t4 = {4, &t3, &t6};
    struct TreeNode t1 = {1, NULL, NULL};
    struct TreeNode t5 = {5, &t1, &t4};
    CHECK(isValidBST(&t5) == false);
    printf("✓ 测试2通过: [5,1,4,null,null,3,6] -> false\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
递归验证每个节点是否在有效范围内。

图示：

    [2, 1, 3]

         2
        / \
       1   3

    ┌─────────────────────────────────────────┐
    │  验证节点 2: 范围 (-∞, ∞) ✓           │
    │  验证节点 1: 范围 (-∞, 2) ✓           │
    │  验证节点 3: 范围 (2, ∞) ✓            │
    │  结果: true                             │
    └─────────────────────────────────────────┘

    反例:
         5
        / \
       1   4
          / \
         3   6

    ┌─────────────────────────────────────────┐
    │  节点 4: 范围 (5, ∞) ✓                │
    │  节点 3: 范围 (5, 4) ✗ (3<5不满足)   │
    │  结果: false                            │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
*/