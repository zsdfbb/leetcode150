/*
LeetCode 101. 对称二叉树 (Symmetric Tree)

题目描述：
给你一个二叉树的根节点 root，检查它是否轴对称。

示例：
输入：root = [1,2,2,3,4,4,3]
输出：true
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

static bool is_mirror(struct TreeNode *t1, struct TreeNode *t2) {
    if (!t1 && !t2) return true;
    if (!t1 || !t2) return false;
    return t1->val == t2->val &&
           is_mirror(t1->left, t2->right) &&
           is_mirror(t1->right, t2->left);
}

bool isSymmetric(struct TreeNode* root) {
    if (!root) return true;
    return is_mirror(root->left, root->right);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* root = [1,2,2,3,4,4,3] */
    struct TreeNode n3l = {3, NULL, NULL};
    struct TreeNode n4l = {4, NULL, NULL};
    struct TreeNode n2l = {2, &n3l, &n4l};
    struct TreeNode n4r = {4, NULL, NULL};
    struct TreeNode n3r = {3, NULL, NULL};
    struct TreeNode n2r = {2, &n4r, &n3r};
    struct TreeNode n1 = {1, &n2l, &n2r};
    CHECK(isSymmetric(&n1) == true);
    printf("✓ 测试1通过: [1,2,2,3,4,4,3] -> true\n");

    /* root = [1,2,2,null,3,null,3] */
    struct TreeNode m3l = {3, NULL, NULL};
    struct TreeNode m2l = {2, NULL, &m3l};
    struct TreeNode m3r = {3, NULL, NULL};
    struct TreeNode m2r = {2, NULL, &m3r};
    struct TreeNode m1 = {1, &m2l, &m2r};
    CHECK(isSymmetric(&m1) == false);
    printf("✓ 测试2通过: [1,2,2,null,3,null,3] -> false\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
递归判断两棵树是否镜像对称。

图示：

    [1,2,2,3,4,4,3]

         1
        / \
       2   2
      / \ / \
     3  4 4  3

    ┌─────────────────────────────────────────┐
    │  比较: left=2 与 right=2 (镜像)        │
    │                                          │
    │  left.left (3) vs right.right (3) ✓    │
    │  left.right (4) vs right.left (4) ✓    │
    │                                          │
    │  结果: 对称                             │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)，h是树高
*/