/*
LeetCode 46. 全排列 (Permutations)

题目描述：
给定一个不含重复数字的数组 nums，返回其所有可能的全排列。可以按任意顺序返回。

示例：
输入：nums = [1,2,3]
输出：[[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
*/
#include <stdio.h>
#include <stdlib.h>

static void backtrack(int *nums, int n, int *used, int *path, int depth, int **res, int *size) {
    if (depth == n) {
        int *sol = malloc(sizeof(int) * (size_t)n);
        for (int i = 0; i < n; i++) sol[i] = path[i];
        res[*size] = sol;
        (*size)++;
        return;
    }

    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        used[i] = 1;
        path[depth] = nums[i];
        backtrack(nums, n, used, path, depth + 1, res, size);
        used[i] = 0;
    }
}

int** permute(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    int total = 1;
    for (int i = 2; i <= numsSize; i++) total *= i;

    int **res = malloc(sizeof(int*) * (size_t)total);
    int *cols = malloc(sizeof(int) * (size_t)total);
    int *path = malloc(sizeof(int) * (size_t)numsSize);
    int *used = calloc((size_t)numsSize, sizeof(int));
    int size = 0;

    backtrack(nums, numsSize, used, path, 0, res, &size);

    free(path);
    free(used);
    for (int i = 0; i < size; i++) cols[i] = numsSize;

    *returnSize = size;
    *returnColumnSizes = cols;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int contains_perm(int **res, int size, const int *exp, int n) {
    for (int i = 0; i < size; i++) {
        int ok = 1;
        for (int j = 0; j < n; j++) {
            if (res[i][j] != exp[j]) { ok = 0; break; }
        }
        if (ok) return 1;
    }
    return 0;
}

int main(void) {
    int n1[] = {1, 2, 3};
    int *cols = NULL;
    int size = 0;
    int **r = permute(n1, 3, &size, &cols);
    CHECK(size == 6);
    CHECK(contains_perm(r, size, (int[]){1, 2, 3}, 3));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试1通过\n");

    int n2[] = {0, 1};
    r = permute(n2, 2, &size, &cols);
    CHECK(size == 2);
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
回溯法。每次从剩余元素中选择一个加入路径。

图示：

    nums = [1, 2, 3]

    ┌─────────────────────────────────────────┐
    │  回溯树:                               │
    │                                          │
    │           []                            │
    │         / | \                           │
    │        1  2  3                          │
    │       /|\ /|\ /|\                      │
    │      23 13 12                          │
    │      |   |   |                         │
    │     [123][132][213]...                 │
    │                                          │
    │  共 3! = 6 种排列                      │
    └─────────────────────────────────────────┘

时间复杂度：O(n! × n)
空间复杂度：O(n)
*/