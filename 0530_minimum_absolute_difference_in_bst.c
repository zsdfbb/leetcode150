/*
LeetCode 530. 二叉搜索树的最小绝对差 (Minimum Absolute Difference in BST)

题目描述：
给你一个二叉搜索树的根节点 root，返回树中任意两不同节点值之间的最小差值。

示例：
输入：root = [4,2,6,1,3]
输出：1
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

static void inorder(struct TreeNode *node, int *prev, int *has_prev, int *min_diff) {
    if (!node) return;
    inorder(node->left, prev, has_prev, min_diff);
    if (*has_prev) {
        int d = node->val - *prev;
        if (d < *min_diff) *min_diff = d;
    }
    *prev = node->val;
    *has_prev = 1;
    inorder(node->right, prev, has_prev, min_diff);
}

int getMinimumDifference(struct TreeNode *root) {
    int prev = 0, has_prev = 0, min_diff = 1000000000;
    inorder(root, &prev, &has_prev, &min_diff);
    return min_diff;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1: root = [4,2,6,1,3] → 1 */
    struct TreeNode n1 = {1, NULL, NULL};
    struct TreeNode n3 = {3, NULL, NULL};
    struct TreeNode n6 = {6, NULL, NULL};
    struct TreeNode n2 = {2, &n1, &n3};
    struct TreeNode n4 = {4, &n2, &n6};
    CHECK(getMinimumDifference(&n4) == 1);
    printf("✓ 测试1通过\n");

    /* 测试2: root = [1,0,48,null,null,12,49] → 1 */
    struct TreeNode t12 = {12, NULL, NULL};
    struct TreeNode t49 = {49, NULL, NULL};
    struct TreeNode t48 = {48, &t12, &t49};
    struct TreeNode t0 = {0, NULL, NULL};
    struct TreeNode t1 = {1, &t0, &t48};
    CHECK(getMinimumDifference(&t1) == 1);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

中序遍历BST，相邻节点差值的最小值即为答案。
（BST 中序遍历得到升序序列，任意两节点的最小差必然出现在相邻元素之间。）

时间复杂度：O(n)
空间复杂度：O(h)，h是树高
*/