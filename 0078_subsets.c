/*
LeetCode 78. 子集 (Subsets)

题目描述：
给你一个整数数组 nums，数组中的元素互不相同。返回该数组所有可能的子集。

示例：
输入：nums = [1,2,3]
输出：[[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
*/
#include <stdio.h>
#include <stdlib.h>

int** subsets(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    int total = 1 << numsSize;   /* 2^n 个子集 */
    int **res = malloc((size_t)total * sizeof(int*));
    int *cols = malloc((size_t)total * sizeof(int));
    int size = 0;

    /* 状态压缩枚举：每个 bit 表示是否选取对应元素 */
    for (int mask = 0; mask < total; mask++) {
        int cnt = 0;
        for (int i = 0; i < numsSize; i++)
            if (mask & (1 << i)) cnt++;
        int *sub = malloc((size_t)cnt * sizeof(int));
        int idx = 0;
        for (int i = 0; i < numsSize; i++)
            if (mask & (1 << i)) sub[idx++] = nums[i];
        res[size] = sub;
        cols[size] = cnt;
        size++;
    }

    *returnSize = size;
    *returnColumnSizes = cols;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int has_subset(int **r, int *cols, int rsize, int *vals, int k) {
    for (int i = 0; i < rsize; i++) {
        if (cols[i] != k) continue;
        int ok = 1;
        for (int j = 0; j < k; j++)
            if (r[i][j] != vals[j]) { ok = 0; break; }
        if (ok) return 1;
    }
    return 0;
}

int main(void) {
    int size;
    int *cols;

    int nums[] = {1, 2, 3};
    int **r = subsets(nums, 3, &size, &cols);
    CHECK(size == 8);
    CHECK(has_subset(r, cols, size, NULL, 0));          /* 空集 */
    CHECK(has_subset(r, cols, size, (int[]){1, 2, 3}, 3));
    CHECK(has_subset(r, cols, size, (int[]){2, 3}, 2));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
回溯法。每个元素有选或不选两种情况。

图示：

    nums = [1, 2, 3]

    ┌─────────────────────────────────────────┐
    │  回溯树:                               │
    │                                          │
    │           [] → 加入结果                 │
    │         / | \                           │
    │        1  2  3                          │
    │       /|  |                             │
    │      2 3  3                             │
    │      |                                   │
    │      3                                   │
    │                                          │
    │  所有子集:                              │
    │  [], [1], [1,2], [1,2,3],             │
    │  [1,3], [2], [2,3], [3]               │
    └─────────────────────────────────────────┘

时间复杂度：O(2^n)
空间复杂度：O(n)
*/