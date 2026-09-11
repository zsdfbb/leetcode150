/*
LeetCode 199. 二叉树的右视图 (Binary Tree Right Side View)

题目描述：
给定一个二叉树的根节点 root，想象自己站在它的右侧，按照从顶部到底部的顺序，返回从右侧所能看到的节点值。

示例：
输入: root = [1,2,3,null,5,null,4]
输出: [1,3,4]
*/
#include <stdio.h>
#include <stdlib.h>

#define CAP 4096

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

int* rightSideView(struct TreeNode* root, int* returnSize) {
    *returnSize = 0;
    if (!root) return NULL;

    struct TreeNode *q[CAP];
    int head = 0, tail = 0;
    q[tail++] = root;

    int *res = malloc((size_t)CAP * sizeof(int));

    while (head < tail) {
        int level_size = tail - head;
        for (int i = 0; i < level_size; i++) {
            struct TreeNode *node = q[head++];
            if (i == level_size - 1) res[(*returnSize)++] = node->val;
            if (node->left) q[tail++] = node->left;
            if (node->right) q[tail++] = node->right;
        }
    }
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 建树: 1(2(-,5), 3(-,4))，与 .py 测试一致 */
    struct TreeNode n5 = {5, NULL, NULL};
    struct TreeNode n2 = {2, NULL, &n5};
    struct TreeNode n4 = {4, NULL, NULL};
    struct TreeNode n3 = {3, NULL, &n4};
    struct TreeNode n1 = {1, &n2, &n3};

    int size;
    int *r = rightSideView(&n1, &size);
    CHECK(size == 3 && r[0] == 1 && r[1] == 3 && r[2] == 4);
    free(r);
    printf("✓ 测试通过: [1,3,4]\n");

    int size2;
    r = rightSideView(NULL, &size2);
    CHECK(size2 == 0 && r == NULL);
    free(r);
    printf("✓ 测试2通过: 空树\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
BFS层序遍历，每层最后一个节点加入结果。

图示：

         1          ← 从右边看
        / \              |
       2   3        ← 看到 1, 3, 4
        \   \
         5   4

    ┌─────────────────────────────────────────┐
    │  层1: [1] → 最后一个: 1               │
    │  层2: [2, 3] → 最后一个: 3            │
    │  层3: [5, 4] → 最后一个: 4            │
    │                                          │
    │  结果: [1, 3, 4]                        │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/