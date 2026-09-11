/*
LeetCode 337. 打家劫舍 III (House Robber III)

题目描述：
小偷又发现了一个新的可行窃的地区。这个地区只有一处入口，树形结构。
如果两个直接相连的房子在同一天晚上被打劫，房屋将自动报警。
给定二叉树的根节点 root，返回在不触动警报的情况下，小偷一晚能够盗取的最高金额。

示例：
输入: root = [3,2,3,null,3,null,1]
输出: 7
*/
#include <stdio.h>
#include <stdlib.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* dfs 返回两个值: *rob = 偷本节点时的最大收益, *skip = 不偷本节点时的最大收益 */
static void dfs(struct TreeNode *node, int *rob, int *skip) {
    if (!node) {
        *rob = 0;
        *skip = 0;
        return;
    }
    int lrob, lskip, rrob, rskip;
    dfs(node->left, &lrob, &lskip);
    dfs(node->right, &rrob, &rskip);

    *rob = node->val + lskip + rskip;              /* 偷本节点, 子节点只能不偷 */
    int lmax = MAX(lrob, lskip);
    int rmax = MAX(rrob, rskip);
    *skip = lmax + rmax;                           /* 不偷本节点, 子节点取各自最优 */
}

int rob(struct TreeNode* root) {
    int a, b;
    dfs(root, &a, &b);
    return MAX(a, b);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1: root = [3,2,3,null,3,null,1] -> 7 */
    struct TreeNode t_right_leaf = {3, NULL, NULL};       /* 左子树 2 的右孩子 3 */
    struct TreeNode t_left_2 = {2, NULL, &t_right_leaf};
    struct TreeNode t_root_right_leaf = {1, NULL, NULL};  /* 右子树 3 的右孩子 1 */
    struct TreeNode t_root_right = {3, NULL, &t_root_right_leaf};
    struct TreeNode root1 = {3, &t_left_2, &t_root_right};
    CHECK(rob(&root1) == 7);
    printf("✓ 测试1通过\n");

    /* 测试2: root = [3,4,5,1,3,null,1] -> 9 */
    struct TreeNode u1 = {1, NULL, NULL};
    struct TreeNode u3 = {3, NULL, NULL};
    struct TreeNode u4 = {4, &u1, &u3};
    struct TreeNode v1 = {1, NULL, NULL};
    struct TreeNode u5 = {5, NULL, &v1};
    struct TreeNode root2 = {3, &u4, &u5};
    CHECK(rob(&root2) == 9);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
后序遍历，每个节点返回 (偷, 不偷) 两种状态的最大值。

图示：

         3
        / \
       4   5
      / \   \
     1   3   1

    ┌─────────────────────────────────────────┐
    │  叶子节点:                              │
    │  节点1: (1, 0)                         │
    │  节点3: (3, 0)                         │
    │  节点1: (1, 0)                         │
    │                                          │
    │  节点4:                                │
    │  rob = 4 + 0 + 0 = 4                  │
    │  skip = max(1,0) + max(3,0) = 4       │
    │  → (4, 4)                              │
    │                                          │
    │  节点5:                                │
    │  rob = 5 + 0 + 0 = 5                  │
    │  skip = 0 + max(1,0) = 1              │
    │  → (5, 1)                              │
    │                                          │
    │  根节点3:                              │
    │  rob = 3 + 4 + 1 = 8                  │
    │  skip = max(4,4) + max(5,1) = 9       │
    │  → (8, 9)                              │
    │                                          │
    │  结果: max(8, 9) = 9                   │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
*/