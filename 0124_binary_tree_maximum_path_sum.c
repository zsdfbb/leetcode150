/*
LeetCode 124. 二叉树中的最大路径和 (Binary Tree Maximum Path Sum)

题目描述：
给你一个二叉树的根节点 root，返回其最大路径和。
路径被定义为一条从树中任意节点出发，沿父节点-子节点连接，达到任意节点的序列。

示例：
输入：root = [1,2,3]
输出：6
*/
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

static int best;

static int dfs(struct TreeNode *node) {
    if (!node) return 0;
    int l = dfs(node->left);
    if (l < 0) l = 0;
    int r = dfs(node->right);
    if (r < 0) r = 0;
    int cur = node->val + l + r;
    if (cur > best) best = cur;
    return node->val + (l > r ? l : r);
}

int maxPathSum(struct TreeNode* root) {
    best = INT_MIN;
    dfs(root);
    return best;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 用例1: root = [1,2,3] */
    struct TreeNode l2 = {2, NULL, NULL};
    struct TreeNode l3 = {3, NULL, NULL};
    struct TreeNode r1 = {1, &l2, &l3};
    CHECK(maxPathSum(&r1) == 6);
    printf("✓ 测试1通过\n");

    /* 用例2: root = [-10,9,20,null,null,15,7] */
    struct TreeNode n15 = {15, NULL, NULL};
    struct TreeNode n7 = {7, NULL, NULL};
    struct TreeNode n20 = {20, &n15, &n7};
    struct TreeNode n9 = {9, NULL, NULL};
    struct TreeNode n_10 = {-10, &n9, &n20};
    CHECK(maxPathSum(&n_10) == 42);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

DFS 返回以当前节点为端点的最大路径和，同时更新全局最大路径和。

核心思想：
对于每个节点，我们计算：
  1. 以此节点为"拐点"（路径经过它向左右两边延伸）的最大路径和 = node.val + max(左增益,0) + max(右增益,0)
      用它更新全局答案。
  2. 向上返回"以该节点为端点的最大单边贡献" = node.val + max(max(左增益,0), max(右增益,0))
      供父节点拼接路径使用。

右增益、左增益为负时取 0（即可以选择不从那边走）。

图示（用例 [-10,9,20,null,null,15,7]）：
    -10
    /  \
   9   20
      /  \
     15   7

    ┌─────────────────────────────────────────┐
    │  节点15: 单边增益=15, 拐点路径=15       │
    │  节点7 : 单边增益=7,  拐点路径=7        │
    │  节点20: 单边增益=20+max(15,7)=35       │
    │          拐点路径=20+15+7=42 → 答案 42 │
    │  节点9 : 单边增益=9                     │
    │  节点-10:单边增益=-10+max(9,35)=25      │
    │  (拐点路径=-10+9+35=34 < 42)           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)，h 是树高（递归深度）
*/