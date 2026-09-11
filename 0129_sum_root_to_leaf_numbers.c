/*
LeetCode 129. 求根节点到叶节点数字之和 (Sum Root to Leaf Numbers)

题目描述：
给你一个二叉树的根节点 root，树中每个节点都存放有一个 0 到 9 之间的数字。
每条从根节点到叶节点的路径都代表一个数字，计算所有路径表示的数字之和。

示例：
输入：root = [1,2,3]
输出：25
解释：从根到叶子的路径 1->2 代表数字 12，1->3 代表数字 13。
     12 + 13 = 25
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

static int dfs(struct TreeNode *node, int current) {
    if (!node) return 0;
    current = current * 10 + node->val;
    if (!node->left && !node->right) return current;
    return dfs(node->left, current) + dfs(node->right, current);
}

int sumNumbers(struct TreeNode* root) {
    return dfs(root, 0);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 用例1: root = [1,2,3] */
    struct TreeNode n2 = {2, NULL, NULL};
    struct TreeNode n3 = {3, NULL, NULL};
    struct TreeNode r1 = {1, &n2, &n3};
    CHECK(sumNumbers(&r1) == 25);
    printf("✓ 测试1通过: 12+13=25\n");

    /* 用例2: root = [4,9,0,5,1] */
    struct TreeNode n5 = {5, NULL, NULL};
    struct TreeNode n1 = {1, NULL, NULL};
    struct TreeNode n9 = {9, &n5, &n1};
    struct TreeNode n0 = {0, NULL, NULL};
    struct TreeNode r4 = {4, &n9, &n0};
    CHECK(sumNumbers(&r4) == 1026);
    printf("✓ 测试2通过: 495+491+40=1026\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
深度优先搜索，每到一个节点更新当前路径表示的数字。

图示：

    root =    4
            /   \
           9     0
          / \
         5   1

    ┌─────────────────────────────────────────┐
    │  路径 4→9→5: 数字 495                   │
    │  路径 4→9→1: 数字 491                   │
    │  路径 4→0:   数字 40                    │
    │                                          │
    │  总和 = 495 + 491 + 40 = 1026           │
    └─────────────────────────────────────────┘

    DFS 过程：
    ┌─────────────────────────────────────────┐
    │  dfs(4, 0):                             │
    │    current = 0*10+4 = 4                 │
    │                                          │
    │    dfs(9, 4):                           │
    │      current = 4*10+9 = 49              │
    │                                          │
    │      dfs(5, 49):                        │
    │        current = 49*10+5 = 495          │
    │        叶子，返回 495                   │
    │                                          │
    │      dfs(1, 49):                        │
    │        current = 49*10+1 = 491          │
    │        叶子，返回 491                   │
    │                                          │
    │    dfs(0, 4):                           │
    │      current = 4*10+0 = 40              │
    │      叶子，返回 40                      │
    │                                          │
    │  总和 = 495 + 491 + 40 = 1026          │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
*/