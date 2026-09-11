/*
LeetCode 222. 完全二叉树的节点个数 (Count Complete Tree Nodes)

题目描述：
给你一棵完全二叉树的根节点 root，求出该树的节点个数。

示例：
输入：root = [1,2,3,4,5,6]
输出：6
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

static int get_depth(struct TreeNode *node) {
    int depth = 0;
    while (node) {
        depth++;
        node = node->left;
    }
    return depth;
}

int countNodes(struct TreeNode* root) {
    if (!root) return 0;

    int left_depth = get_depth(root->left);
    int right_depth = get_depth(root->right);

    if (left_depth == right_depth) {
        /* 左子树是满二叉树，节点数 = 2^left_depth，再递归数右子树 */
        return (1 << left_depth) + countNodes(root->right);
    } else {
        /* 右子树是满二叉树，节点数 = 2^right_depth，再递归数左子树 */
        return (1 << right_depth) + countNodes(root->left);
    }
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 建树: [1,2,3,4,5,6] */
    struct TreeNode nodes[6];
    for (int i = 0; i < 6; i++) {
        nodes[i].val = i + 1;
        nodes[i].left = nodes[i].right = NULL;
    }
    nodes[0].left = &nodes[1];
    nodes[0].right = &nodes[2];
    nodes[1].left = &nodes[3];
    nodes[1].right = &nodes[4];
    nodes[2].left = &nodes[5];

    CHECK(countNodes(&nodes[0]) == 6);
    printf("✓ 测试1通过\n");

    CHECK(countNodes(NULL) == 0);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

利用完全二叉树性质，比较左右子树深度。若相等则左子树是满二叉树。
*/