/*
LeetCode 114. 二叉树展开为链表 (Flatten Binary Tree to Linked List)

题目描述：
给你二叉树的根结点 root，请你将它展开为一个单链表：
展开后的单链表应该与二叉树的前序遍历顺序相同，使用 right 子节点指针指向下一个节点。

示例：
输入: root = [1,2,5,3,4,null,6]
输出: [1,null,2,null,3,null,4,null,5,null,6]
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

void flatten(struct TreeNode* root) {
    struct TreeNode *curr = root;
    while (curr) {
        if (curr->left) {
            /* 找到左子树的最右节点(前驱) */
            struct TreeNode *predecessor = curr->left;
            while (predecessor->right)
                predecessor = predecessor->right;
            /* 前驱的 right 接到当前节点的右子树 */
            predecessor->right = curr->right;
            /* 左子树搬到 right 位置, 清空 left */
            curr->right = curr->left;
            curr->left = NULL;
        }
        curr = curr->right;
    }
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 建树: root = [1,2,5,3,4,null,6], 栈上节点直接构造 */
    struct TreeNode n6 = {6, NULL, NULL};
    struct TreeNode n3 = {3, NULL, NULL};
    struct TreeNode n4 = {4, NULL, NULL};
    struct TreeNode n2 = {2, &n3, &n4};
    struct TreeNode n5 = {5, NULL, &n6};
    struct TreeNode n1 = {1, &n2, &n5};

    flatten(&n1);

    /* 展开后按 right 链遍历, 期望 [1,2,3,4,5,6] 且所有 left 为 NULL */
    int expect[] = {1, 2, 3, 4, 5, 6};
    struct TreeNode *cur = &n1;
    for (int i = 0; i < 6; i++, cur = cur->right) {
        CHECK(cur && cur->val == expect[i]);
        CHECK(cur->left == NULL);
    }
    CHECK(cur == NULL);
    printf("✓ 测试通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
将左子树插入到右子树位置，将原右子树接到左子树的最右节点。

图示：

    原始:         展开后:
       1              1
      / \              \
     2   5      →       2
    / \   \              \
   3   4   6              3
                           \
                            4
                             \
                              5
                               \
                                6

    ┌─────────────────────────────────────────┐
    │  步骤1: 找到 2 的最右节点 4            │
    │  4.right = 5 (原右子树)                │
    │                                          │
    │  步骤2: 1.right = 2, 1.left = None    │
    │                                          │
    │  步骤3: 2 的左子树处理完毕            │
    │  继续处理 3, 4, 5, 6                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/