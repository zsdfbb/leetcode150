/*
LeetCode 106. 从中序与后序遍历序列构造二叉树 (Construct Binary Tree from Inorder and Postorder Traversal)

题目描述：
给定两个整数数组 inorder 和 postorder ，其中 inorder 是二叉树的中序遍历，
postorder 是同一棵树的后序遍历，请你构造并返回这颗二叉树。

示例：
输入: inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]
输出: [3,9,20,null,null,15,7]
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* 递归: 后序末位是根, 用中序分割左右子树 */
static struct TreeNode* build(int *inorder, int inL, int inR,
                              int *postorder, int postL, int postR) {
    if (inL > inR) return NULL;

    struct TreeNode *node = malloc(sizeof(*node));
    node->val = postorder[postR];
    node->left = NULL;
    node->right = NULL;

    /* 在中序中找到根的位置 */
    int mid = inL;
    while (inorder[mid] != postorder[postR]) mid++;

    int leftLen = mid - inL;
    node->left  = build(inorder, inL, mid - 1, postorder, postL, postL + leftLen - 1);
    node->right = build(inorder, mid + 1, inR, postorder, postL + leftLen, postR - 1);
    return node;
}

struct TreeNode* buildTree(int *inorder, int inorderSize, int *postorder, int postorderSize) {
    return build(inorder, 0, inorderSize - 1, postorder, 0, postorderSize - 1);
}

/* ---------- 测试辅助 ---------- */

static int inorder_traverse(struct TreeNode *root, int *out) {
    if (!root) return 0;
    int n = 0;
    n += inorder_traverse(root->left, out + n);
    out[n++] = root->val;
    n += inorder_traverse(root->right, out + n);
    return n;
}

static int postorder_traverse(struct TreeNode *root, int *out) {
    if (!root) return 0;
    int n = 0;
    n += postorder_traverse(root->left, out + n);
    n += postorder_traverse(root->right, out + n);
    out[n++] = root->val;
    return n;
}

typedef struct {
    int val;
    int is_null;
} LNode;

/* 按层序遍历: 空位记录 is_null=1, 去掉末尾连续 null */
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
    int in[]  = {9, 3, 15, 20, 7};
    int post[] = {9, 15, 7, 20, 3};

    struct TreeNode *root = buildTree(in, 5, post, 5);

    /* 中序 / 后序遍历验证 */
    int trav[16];
    int n = inorder_traverse(root, trav);
    CHECK(n == 5 && eq(trav, (int[]){9, 3, 15, 20, 7}, 5));
    n = postorder_traverse(root, trav);
    CHECK(n == 5 && eq(trav, (int[]){9, 15, 7, 20, 3}, 5));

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

    /* 测试2: 空树 */
    CHECK(buildTree(NULL, 0, NULL, 0) == NULL);
    printf("✓ 测试2通过\n");

    /* 测试3: 单节点 */
    int in3[] = {1};
    int p3[] = {1};
    struct TreeNode *root2 = buildTree(in3, 1, p3, 1);
    CHECK(root2->val == 1 && root2->left == NULL && root2->right == NULL);
    printf("✓ 测试3通过\n");
    free_tree(root2);

    /* 测试4: 左斜树 inorder = [2,1], postorder = [2,1] */
    int in4[] = {2, 1};
    int p4[] = {2, 1};
    struct TreeNode *root3 = buildTree(in4, 2, p4, 2);
    CHECK(root3->val == 1 && root3->left && root3->left->val == 2 && root3->right == NULL);
    printf("✓ 测试4通过\n");
    free_tree(root3);

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
后序遍历的最后一个元素一定是根节点。在中序遍历中找到该根节点的位置 mid，
则 mid 左侧是左子树的中序序列，mid 右侧是右子树的中序序列。
对应的后序序列也可以按长度切分:左子树取前 mid 个,右子树取中间部分(去掉末尾根)。

图示：

    inorder  = [9, 3, 15, 20, 7]
    postorder = [9, 15, 7, 20, 3]

              3       ← postorder[-1]
             / \
            9   20    ← inorder 中 3 的位置分割
               /  \
              15   7

    切分过程:
    ┌─────────────────────────────────────────┐
    │  postorder 末位 = 3 → 根                │
    │  inorder 中 3 的位置 mid = 1            │
    │                                          │
    │  左子树:                                  │
    │    inorder  = [9]                       │
    │    postorder = [9]                      │
    │  右子树:                                  │
    │    inorder  = [15, 20, 7]               │
    │    postorder = [15, 7, 20]              │
    │                                          │
    │  右子树继续:                              │
    │    postorder 末位 = 20 → 根             │
    │    inorder 中 20 位置 mid = 1            │
    │    左: inorder=[15], postorder=[15]    │
    │    右: inorder=[7], postorder=[7]      │
    └─────────────────────────────────────────┘

时间复杂度：O(n^2)（inorder.index 是 O(n)，递归 n 层）
空间复杂度：O(n^2)（切片创建新数组），可优化到 O(n) 用哈希表定位 mid
*/