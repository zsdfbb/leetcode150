/*
LeetCode 173. 二叉搜索树迭代器 (Binary Search Tree Iterator)

题目描述：
实现一个二叉搜索树迭代器类 BSTIterator，表示一个按中序遍历二叉搜索树的迭代器。
BSTIterator(TreeNode root) 初始化 BSTIterator 类的一个对象，BST 的根节点 root 作为类的成员变量给出。
int next() 返回BST中下一个最小的数。
boolean hasNext() 如果向树中遍历还有元素，则返回 true。

示例：
输入: root = [7,3,15,null,9,20]
输出: [3,7,9,15,20]
*/
#include <stdio.h>
#include <stdlib.h>

#define CAP 256

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* 迭代器用栈保存"待访问"路径上的节点，模拟中序遍历 */
typedef struct {
    struct TreeNode *stack[CAP];
    int top;
} BSTIterator;

static void push_leftmost(BSTIterator *it, struct TreeNode *node) {
    while (node) {
        it->stack[it->top++] = node;
        node = node->left;
    }
}

BSTIterator* bSTIteratorCreate(struct TreeNode *root) {
    BSTIterator *it = malloc(sizeof(BSTIterator));
    it->top = 0;
    push_leftmost(it, root);
    return it;
}

int bSTIteratorNext(BSTIterator *obj) {
    struct TreeNode *node = obj->stack[--obj->top];
    if (node->right) push_leftmost(obj, node->right);
    return node->val;
}

int bSTIteratorHasNext(BSTIterator *obj) {
    return obj->top > 0;
}

void bSTIteratorFree(BSTIterator *obj) {
    free(obj);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 建树: 7(3(-,9), 15(-,20))，与 .py 测试一致 */
    struct TreeNode n9  = {9,  NULL, NULL};
    struct TreeNode n3  = {3,  NULL, &n9};
    struct TreeNode n20 = {20, NULL, NULL};
    struct TreeNode n15 = {15, NULL, &n20};
    struct TreeNode n7  = {7,  &n3, &n15};

    BSTIterator *it = bSTIteratorCreate(&n7);
    int expect[] = {3, 9, 7, 15, 20};
    int n = 0;
    while (bSTIteratorHasNext(it)) {
        int v = bSTIteratorNext(it);
        CHECK(n < 5 && v == expect[n]);
        n++;
    }
    CHECK(n == 5);
    bSTIteratorFree(it);
    printf("✓ 测试通过: 中序遍历 = [3,9,7,15,20]\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
使用栈模拟中序遍历。初始化时把根节点到最左叶子路径上的所有节点入栈；
每次 next() 弹出栈顶（即当前最小值），若它有右子树，则把右子树的最左路径压栈。

图示：

         7
        / \
       3   15
        \    \
         9    20

    ┌─────────────────────────────────────────┐
    │  初始化: 压入 7 → 3                      │
    │  stack = [7, 3]                           │
    │                                           │
    │  next(): 弹出 3 → 3，其右子树 9 入栈     │
    │  stack = [7, 9]                           │
    │  next(): 弹出 9 → 9                       │
    │  stack = [7]                              │
    │  next(): 弹出 7 → 7，其右子树 15 入栈    │
    │  stack = [15]                             │
    │  next(): 弹出 15 → 15，右子树 20 入栈    │
    │  next(): 弹出 20 → 20                     │
    │                                           │
    │  遍历顺序: 3 → 9 → 7 → 15 → 20           │
    └─────────────────────────────────────────┘

时间复杂度：hasNext O(1)，共 n 次 next() 均摊 O(1)
空间复杂度：O(h)，h 是树高（栈的最大深度）
*/