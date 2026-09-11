/*
LeetCode 230. 二叉搜索树中第K小的元素 (Kth Smallest Element in a BST)

题目描述：
给定一个二叉搜索树的根节点 root 和一个整数 k，请设计一个算法查找其中第 k 小的元素。

示例：
输入: root = [3,1,4,null,2], k = 1
输出: 1
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

int kthSmallest(struct TreeNode* root, int k) {
    struct TreeNode *stack[10000];
    int top = 0;
    struct TreeNode *cur = root;

    while (top > 0 || cur) {
        while (cur) {
            stack[top++] = cur;
            cur = cur->left;
        }
        cur = stack[--top];
        k--;
        if (k == 0) return cur->val;
        cur = cur->right;
    }
    return -1;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 建树: root = [3,1,4,null,2], 用栈上节点直接构造 */
    struct TreeNode n2 = {2, NULL, NULL};
    struct TreeNode n1 = {1, NULL, &n2};
    struct TreeNode n4 = {4, NULL, NULL};
    struct TreeNode n3 = {3, &n1, &n4};

    CHECK(kthSmallest(&n3, 1) == 1);
    printf("✓ 测试1通过\n");

    /* 建树: root = [5,3,6,2,4,null,null,1] */
    struct TreeNode m1 = {1, NULL, NULL};
    struct TreeNode m2 = {2, &m1, NULL};
    struct TreeNode m4 = {4, NULL, NULL};
    struct TreeNode m3 = {3, &m2, &m4};
    struct TreeNode m6 = {6, NULL, NULL};
    struct TreeNode m5 = {5, &m3, &m6};

    CHECK(kthSmallest(&m5, 3) == 3);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
中序遍历BST得到有序序列，返回第k个元素。

图示：

    root = [3,1,4,null,2], k = 1

            3
           / \
          1   4
           \
            2

    ┌─────────────────────────────────────────┐
    │  中序遍历序列: 1, 2, 3, 4              │
    │  第 1 小的元素 = 1                     │
    │  第 2 小的元素 = 2                     │
    │  ...                                    │
    │  用显式栈实现迭代式中序遍历,          │
    │  每弹出一个节点就把 k-1,              │
    │  k 减到 0 时即为答案                  │
    └─────────────────────────────────────────┘

时间复杂度：O(H + k)，H 为树高（最坏为 O(n)）
空间复杂度：O(H)，栈中最多存树高的节点
*/