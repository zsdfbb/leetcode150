/*
LeetCode 105. 从前序与中序遍历序列构造二叉树 (Construct Binary Tree from Preorder and Inorder Traversal)

题目描述：
给定两个整数数组 preorder 和 inorder，其中 preorder 是二叉树的前序遍历，inorder 是同一棵树的中序遍历。
请构造二叉树并返回其根节点。

示例：
输入: preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
输出: [3,9,20,null,null,15,7]
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* 递归: 用下标区间在 preorder/inorder 中定位左右子树 */
static struct TreeNode* build(int *preorder, int preL, int preR,
                              int *inorder, int inL, int inR) {
    if (preL > preR) return NULL;

    struct TreeNode *node = malloc(sizeof(*node));
    node->val = preorder[preL];
    node->left = NULL;
    node->right = NULL;

    /* 在中序中找到根的位置 */
    int mid = inL;
    while (inorder[mid] != preorder[preL]) mid++;

    int leftLen = mid - inL;
    node->left  = build(preorder, preL + 1, preL + leftLen, inorder, inL, mid - 1);
    node->right = build(preorder, preL + leftLen + 1, preR, inorder, mid + 1, inR);
    return node;
}

struct TreeNode* buildTree(int *preorder, int preorderSize, int *inorder, int inorderSize) {
    return build(preorder, 0, preorderSize - 1, inorder, 0, inorderSize - 1);
}

/* ---------- 测试辅助 ---------- */

static int preorder_traverse(struct TreeNode *root, int *out) {
    if (!root) return 0;
    int n = 0;
    out[n++] = root->val;
    n += preorder_traverse(root->left, out + n);
    n += preorder_traverse(root->right, out + n);
    return n;
}

typedef struct {
    int val;
    int is_null;
} LNode;

/* 按层序遍历: 空位记录 is_null=1, 去掉末尾连续 null(与 Python tree_to_list 一致) */
static int level_order(struct TreeNode *root, LNode *out, int cap) {
    (void)cap;
    if (!root) return 0;
    struct TreeNode *q[128];
    int head = 0, tail = 0, n = 0;
    q[tail++] = root;
    while (head < tail) {
        struct TreeNode *node = q[head++];
        if (node) {
            out[n].val = node->val; out[n].is_null = 0; n++;
            q[tail++] = node->left;
            q[tail++] = node->right;
        } else {
            out[n].val = 0; out[n].is_null = 1; n++;
        }
    }
    while (n > 0 && out[n - 1].is_null) n--;
    return n;
}

static void print_level_order(struct TreeNode *root) {
    LNode buf[128];
    int n = level_order(root, buf, 128);
    printf("[");
    for (int i = 0; i < n; i++) {
        if (i) printf(",");
        if (buf[i].is_null) printf("null");
        else printf("%d", buf[i].val);
    }
    printf("]\n");
}

static int eq(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

static void free_tree(struct TreeNode *root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int pre[] = {3, 9, 20, 15, 7};
    int in[]  = {9, 3, 15, 20, 7};

    struct TreeNode *root = buildTree(pre, 5, in, 5);

    /* 前序遍历验证 */
    int trav[16];
    int n = preorder_traverse(root, trav);
    CHECK(n == 5 && eq(trav, (int[]){3, 9, 20, 15, 7}, 5));

    /* 按层序遍历验证: 期望 [3,9,20,null,null,15,7] */
    LNode lo[16];
    n = level_order(root, lo, 16);
    CHECK(n == 7);
    CHECK(lo[0].is_null == 0 && lo[0].val == 3);
    CHECK(lo[1].is_null == 0 && lo[1].val == 9);
    CHECK(lo[2].is_null == 0 && lo[2].val == 20);
    CHECK(lo[3].is_null == 1);
    CHECK(lo[4].is_null == 1);
    CHECK(lo[5].is_null == 0 && lo[5].val == 15);
    CHECK(lo[6].is_null == 0 && lo[6].val == 7);
    printf("按层序遍历: ");
    print_level_order(root);

    printf("✓ 测试1通过\n");

    free_tree(root);
    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
前序遍历第一个元素是根节点，在中序遍历中找到根的位置，左边是左子树，右边是右子树。

图示：

    preorder = [3, 9, 20, 15, 7]
    inorder =  [9, 3, 15, 20, 7]

    ┌─────────────────────────────────────────┐
    │  根 = 3 (preorder[0])                  │
    │  中序中 3 的位置 = 1                    │
    │                                          │
    │  左子树:                                │
    │    preorder = [9]                       │
    │    inorder = [9]                        │
    │    → 节点 9                             │
    │                                          │
    │  右子树:                                │
    │    preorder = [20, 15, 7]              │
    │    inorder = [15, 20, 7]               │
    │    → 根 20，左 15，右 7                │
    │                                          │
    │  构造结果:                              │
    │       3                                 │
    │      / \                                │
    │     9  20                               │
    │        / \                              │
    │       15  7                             │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/