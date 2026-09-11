/*
LeetCode 103. 二叉树的锯齿形层序遍历 (Binary Tree Zigzag Level Order Traversal)

题目描述：
给定一个二叉树，返回其节点值的锯齿形层序遍历。（即先从左往右，再从右往左进行下一层遍历，
以此类推，层与层之间交替进行）。

示例：
输入：root = [3,9,20,null,null,15,7]
输出：[[3],[20,9],[15,7]]
*/
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

static void reverse(int *arr, int n) {
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        int t = arr[i];
        arr[i] = arr[j];
        arr[j] = t;
    }
}

static int count_nodes(struct TreeNode *root) {
    if (!root) return 0;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

int** zigzagLevelOrder(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    int total = count_nodes(root);
    if (total == 0) {
        *returnSize = 0;
        *returnColumnSizes = NULL;
        return NULL;
    }

    struct TreeNode **queue = malloc((size_t)total * sizeof(*queue));
    int head = 0, tail = 0;
    queue[tail++] = root;

    int **result = malloc((size_t)total * sizeof(int*));
    int *cols = malloc((size_t)total * sizeof(int));
    int level_count = 0;
    int left_to_right = 1;   /* 0层起从左到右 */

    while (head < tail) {
        int level_size = tail - head;
        int *level = malloc((size_t)level_size * sizeof(int));
        for (int i = 0; i < level_size; i++) {
            struct TreeNode *node = queue[head++];
            level[i] = node->val;
            if (node->left) queue[tail++] = node->left;
            if (node->right) queue[tail++] = node->right;
        }
        if (!left_to_right) reverse(level, level_size);
        result[level_count] = level;
        cols[level_count] = level_size;
        level_count++;
        left_to_right = !left_to_right;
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
    int **r = zigzagLevelOrder(&n3, &size, &cols);
    CHECK(size == 3);
    CHECK(cols[0] == 1 && r[0][0] == 3);
    CHECK(cols[1] == 2 && r[1][0] == 20 && r[1][1] == 9);
    CHECK(cols[2] == 2 && r[2][0] == 15 && r[2][1] == 7);
    free_2d(r, cols, size);
    printf("✓ 测试1通过: [3,9,20,null,null,15,7] -> [[3],[20,9],[15,7]]\n");

    r = zigzagLevelOrder(NULL, &size, &cols);
    CHECK(size == 0 && r == NULL);
    printf("✓ 测试2通过: 空树 -> []\n");

    /* root2 = [1,2,3,4,null,null,5] */
    struct TreeNode s5 = {5, NULL, NULL};
    struct TreeNode s3 = {3, NULL, &s5};
    struct TreeNode s4 = {4, NULL, NULL};
    struct TreeNode s2 = {2, &s4, NULL};
    struct TreeNode s1 = {1, &s2, &s3};

    r = zigzagLevelOrder(&s1, &size, &cols);
    CHECK(size == 3);
    CHECK(cols[0] == 1 && r[0][0] == 1);
    CHECK(cols[1] == 2 && r[1][0] == 3 && r[1][1] == 2);
    CHECK(cols[2] == 2 && r[2][0] == 4 && r[2][1] == 5);
    free_2d(r, cols, size);
    printf("✓ 测试3通过: [1,2,3,4,null,null,5] -> [[1],[3,2],[4,5]]\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
BFS 层序遍历，收集每一层的节点值。偶数层（0,2,4...）从左到右，
奇数层（1,3,5...）从右到左。使用 left_to_right 标志位切换方向。

图示：

         3
        / \
       9  20
          / \
         15  7

    ┌─────────────────────────────────────────┐
    │  第 0 层（左→右）：[3]                  │
    │  第 1 层（右→左）：[20, 9]              │
    │  第 2 层（左→右）：[15, 7]              │
    └─────────────────────────────────────────┘

    反转处理：
    ┌─────────────────────────────────────────┐
    │  3 的左子=9，右子=20                   │
    │  BFS 按左→右遍历，第 1 层收集 = [9,20] │
    │  锯齿形要求第 1 层（右→左）输出 [20,9] │
    │  → 需要反转                            │
    │                                          │
    │  第 2 层：20 的左子=15，右子=7         │
    │  BFS 收集 = [15,7]                     │
    │  锯齿形第 2 层（左→右）输出 [15,7]     │
    │  → 无需反转                            │
    │                                          │
    │  结论：偶数层保持，奇数层反转           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/