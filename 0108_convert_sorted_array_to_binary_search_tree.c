/*
LeetCode 108. 将有序数组转换为二叉搜索树 (Convert Sorted Array to Binary Search Tree)

题目描述：
给你一个整数数组 nums，其中元素已经按升序排列，请你将其转换为一棵高度平衡二叉搜索树。

示例：
输入: nums = [-10,-3,0,5,9]
输出: [0,-3,9,-10,null,5]
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* 递归: 每次取中间元素作为根, 保证高度平衡 */
static struct TreeNode* helper(int *nums, int lo, int hi) {
    if (lo > hi) return NULL;
    int mid = (lo + hi) / 2;
    struct TreeNode *node = malloc(sizeof(*node));
    node->val = nums[mid];
    node->left = helper(nums, lo, mid - 1);
    node->right = helper(nums, mid + 1, hi);
    return node;
}

struct TreeNode* sortedArrayToBST(int *nums, int numsSize) {
    return helper(nums, 0, numsSize - 1);
}

/* ---------- 测试辅助 ---------- */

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

static void free_tree(struct TreeNode *root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int nums[] = {-10, -3, 0, 5, 9};
    struct TreeNode *root = sortedArrayToBST(nums, 5);

    CHECK(root != NULL);
    CHECK(root->val == 0);   /* 中间元素作为根 */

    /* 按层序遍历验证: 左 0 右 5, 5 再挂右 9 —— 期望 [0,-10,5,null,-3,null,9] */
    LNode lo[16];
    int n = level_order(root, lo, 16);
    CHECK(n == 7);
    CHECK(lo[0].is_null == 0 && lo[0].val == 0);
    CHECK(lo[1].is_null == 0 && lo[1].val == -10);
    CHECK(lo[2].is_null == 0 && lo[2].val == 5);
    CHECK(lo[3].is_null == 1);
    CHECK(lo[4].is_null == 0 && lo[4].val == -3);
    CHECK(lo[5].is_null == 1);
    CHECK(lo[6].is_null == 0 && lo[6].val == 9);
    printf("按层序遍历: ");
    print_level_order(root);

    printf("✓ 测试通过!\n");
    free_tree(root);

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

取中间元素作为根节点，递归构建左右子树。
*/