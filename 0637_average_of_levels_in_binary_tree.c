/*
LeetCode 637. 二叉树的层平均值 (Average of Levels in Binary Tree)

题目描述：
给定一个非空二叉树的根节点 root ,以数组的形式返回每一层节点的平均值。
与实际答案相差 10^-5 以内的答案可以被接受。

示例：
输入：root = [3,9,20,null,null,15,7]
输出：[3.00000,14.50000,11.00000]
解释：第 0 层的平均值是 3,第 1 层是 (9 + 20) / 2 = 14.5,第 2 层是 (15 + 7) / 2 = 11
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

double* averageOfLevels(struct TreeNode *root, int *returnSize) {
    if (!root) {
        *returnSize = 0;
        return NULL;
    }

    struct TreeNode *queue[10000];
    int head = 0, tail = 0;
    queue[tail++] = root;

    double *res = malloc(10000 * sizeof(double));
    int size = 0;

    while (head < tail) {
        int cnt = tail - head;
        long long sum = 0;
        for (int i = 0; i < cnt; i++) {
            struct TreeNode *node = queue[head++];
            sum += node->val;
            if (node->left) queue[tail++] = node->left;
            if (node->right) queue[tail++] = node->right;
        }
        res[size++] = (double)sum / (double)cnt;
    }

    *returnSize = size;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int size;
    double *r;

    /* 测试1: root = [3,9,20,null,null,15,7] → [3.0, 14.5, 11.0] */
    struct TreeNode n7 = {7, NULL, NULL};
    struct TreeNode n15 = {15, NULL, NULL};
    struct TreeNode n20 = {20, &n15, &n7};
    struct TreeNode n9 = {9, NULL, NULL};
    struct TreeNode n3 = {3, &n9, &n20};
    r = averageOfLevels(&n3, &size);
    CHECK(size == 3);
    CHECK(r[0] > 3.0 - 1e-5 && r[0] < 3.0 + 1e-5);
    CHECK(r[1] > 14.5 - 1e-5 && r[1] < 14.5 + 1e-5);
    CHECK(r[2] > 11.0 - 1e-5 && r[2] < 11.0 + 1e-5);
    free(r);
    printf("✓ 测试1通过\n");

    /* 测试2: 空树 → [] */
    r = averageOfLevels(NULL, &size);
    CHECK(size == 0 && r == NULL);
    free(r);
    printf("✓ 测试2通过\n");

    /* 测试3: [2147483647,2147483647,2147483647] */
    struct TreeNode t2 = {2147483647, NULL, NULL};
    struct TreeNode t1 = {2147483647, NULL, NULL};
    struct TreeNode t0 = {2147483647, &t1, &t2};
    r = averageOfLevels(&t0, &size);
    CHECK(size == 2);
    CHECK(r[0] > 2147483647.0 - 1e-5 && r[0] < 2147483647.0 + 1e-5);
    CHECK(r[1] > 2147483647.0 - 1e-5 && r[1] < 2147483647.0 + 1e-5);
    free(r);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
BFS 层序遍历。在处理每一层时,用 level_sum 累加该层所有节点的值,
再除以该层节点数 level_count（即当前队列长度）,即得该层平均值。

图示：

         3
        / \
       9  20
          / \
         15  7

    ┌─────────────────────────────────────────┐
    │  初始: queue = [3]                      │
    │                                          │
    │  第 0 层:                                │
    │    level_sum = 3, count = 1            │
    │    avg = 3 / 1 = 3.0                   │
    │    入队: 9, 20                          │
    │                                          │
    │  第 1 层:                                │
    │    level_sum = 9 + 20 = 29, count = 2  │
    │    avg = 29 / 2 = 14.5                 │
    │    入队: 15, 7                          │
    │                                          │
    │  第 2 层:                                │
    │    level_sum = 15 + 7 = 22, count = 2  │
    │    avg = 22 / 2 = 11.0                 │
    └─────────────────────────────────────────┘

    结果: [3.0, 14.5, 11.0]

时间复杂度：O(n)
空间复杂度：O(m),m 是某一层最大节点数(队列最大长度)
*/