/*
LeetCode 100. 相同的树 (Same Tree)

题目描述：
给你两棵二叉树的根节点 p 和 q，编写一个函数来检验这两棵树是否相同。
如果两个树在结构相同，并且节点具有相同的值，则认为它们是相同的。

示例：
输入：p = [1,2,3], q = [1,2,3]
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

bool isSameTree(struct TreeNode* p, struct TreeNode* q) {
    if (!p && !q) return true;
    if (!p || !q) return false;
    return p->val == q->val &&
           isSameTree(p->left, q->left) &&
           isSameTree(p->right, q->right);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1: p = [1,2,3], q = [1,2,3] */
    struct TreeNode p3 = {3, NULL, NULL};
    struct TreeNode p2 = {2, NULL, NULL};
    struct TreeNode p1 = {1, &p2, &p3};
    struct TreeNode q3 = {3, NULL, NULL};
    struct TreeNode q2 = {2, NULL, NULL};
    struct TreeNode q1 = {1, &q2, &q3};
    CHECK(isSameTree(&p1, &q1) == true);
    printf("✓ 测试1通过: 相同树\n");

    /* 测试2: p = [1,2], q = [1,null,2] */
    struct TreeNode p2b = {2, NULL, NULL};
    struct TreeNode p1b = {1, &p2b, NULL};
    struct TreeNode q2b = {2, NULL, NULL};
    struct TreeNode q1b = {1, NULL, &q2b};
    CHECK(isSameTree(&p1b, &q1b) == false);
    printf("✓ 测试2通过: 不同结构\n");

    /* 测试3: p = [1,2,1], q = [1,1,2] */
    struct TreeNode p2c = {2, NULL, NULL};
    struct TreeNode p1c2 = {1, NULL, NULL};
    struct TreeNode p1c = {1, &p2c, &p1c2};
    struct TreeNode q1c2 = {1, NULL, NULL};
    struct TreeNode q2c = {2, NULL, NULL};
    struct TreeNode q1c = {1, &q1c2, &q2c};
    CHECK(isSameTree(&p1c, &q1c) == false);
    printf("✓ 测试3通过: 不同值\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
递归比较。两个树相同当且仅当：根节点值相同，且左右子树分别相同。

图示：

    p:     1        q:     1
          / \             / \
         2   3           2   3

    ┌─────────────────────────────────────────┐
    │  比较 p.val=1 和 q.val=1 → 相同        │
    │                                          │
    │  比较 p.left(2) 和 q.left(2)           │
    │  比较 p.right(3) 和 q.right(3)         │
    │                                          │
    │  所有节点都相同 → True                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
*/