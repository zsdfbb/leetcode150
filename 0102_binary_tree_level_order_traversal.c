/*
LeetCode 102. 二叉树的层序遍历 (Binary Tree Level Order Traversal)

题目描述：
给你二叉树的根节点 root，返回其节点值的层序遍历。即从左到右，逐层遍历。

示例：
输入：root = [3,9,20,null,null,15,7]
输出：[[3],[9,20],[15,7]]
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

static int count_nodes(struct TreeNode *root) {
    if (!root) return 0;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

int** levelOrder(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    int total = count_nodes(root);
    if (total == 0) {
        *returnSize = 0;
        *returnColumnSizes = NULL;
        return NULL;
    }

    /* 用数组当队列，容量为节点总数即可 */
    struct TreeNode **queue = malloc((size_t)total * sizeof(*queue));
    int head = 0, tail = 0;
    queue[tail++] = root;

    int **result = malloc((size_t)total * sizeof(int*));
    int *cols = malloc((size_t)total * sizeof(int));
    int level_count = 0;

    while (head < tail) {
        int level_size = tail - head;
        int *level = malloc((size_t)level_size * sizeof(int));
        for (int i = 0; i < level_size; i++) {
            struct TreeNode *node = queue[head++];
            level[i] = node->val;
            if (node->left) queue[tail++] = node->left;
            if (node->right) queue[tail++] = node->right;
        }
        result[level_count] = level;
        cols[level_count] = level_size;
        level_count++;
    }

    free(queue);
    *returnSize = level_count;
    *returnColumnSizes = cols;
    return result;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static void free_2d(int **res, int *cols, int n) {
    for (int i = 0; i < n; i++) free(res[i]);
    free(res);
    free(cols);
}

int main(void) {
    /* root = [3,9,20,null,null,15,7] */
    struct TreeNode n7 = {7, NULL, NULL};
    struct TreeNode n15 = {15, NULL, NULL};
    struct TreeNode n20 = {20, &n15, &n7};
    struct TreeNode n9 = {9, NULL, NULL};
    struct TreeNode n3 = {3, &n9, &n20};

    int size;
    int *cols;
    int **r = levelOrder(&n3, &size, &cols);
    CHECK(size == 3);
    CHECK(cols[0] == 1 && r[0][0] == 3);
    CHECK(cols[1] == 2 && r[1][0] == 9 && r[1][1] == 20);
    CHECK(cols[2] == 2 && r[2][0] == 15 && r[2][1] == 7);
    free_2d(r, cols, size);

    /* 空树 */
    r = levelOrder(NULL, &size, &cols);
    CHECK(size == 0 && r == NULL);
    printf("✓ 测试通过: [[3],[9,20],[15,7]] 且空树返回空\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
BFS，用队列逐层遍历。

图示：

         3
        / \
       9  20
          / \
         15  7

    ┌─────────────────────────────────────────┐
    │  队列初始: [3]                          │
    │  层1: 弹出3 → 收集[3], 入队9,20        │
    │  队列: [9, 20]                          │
    │  层2: 弹出9,20 → 收集[9,20], 入队15,7  │
    │  队列: [15, 7]                          │
    │  层3: 弹出15,7 → 收集[15,7]            │
    │                                          │
    │  结果: [[3],[9,20],[15,7]]             │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/