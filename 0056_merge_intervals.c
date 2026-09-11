/*
LeetCode 56. 合并区间 (Merge Intervals)

题目描述：
以数组 intervals 表示若干个区间的集合，其中单个区间为 intervals[i] = [starti, endi]。
请你合并所有重叠的区间，返回一个不重叠的区间数组。

示例：
输入：intervals = [[1,3],[2,6],[8,10],[15,18]]
输出：[[1,6],[8,10],[15,18]]
*/
#include <stdio.h>
#include <stdlib.h>

static int cmp_interval(const void *a, const void *b) {
    const int *x = *(const int *const *)a;
    const int *y = *(const int *const *)b;
    return (x[0] > y[0]) - (x[0] < y[0]);
}

int** merge(int** intervals, int intervalsSize, int* intervalsColSize, int* returnSize, int** returnColumnSizes) {
    (void)intervalsColSize;
    qsort(intervals, (size_t)intervalsSize, sizeof(int*), cmp_interval);

    int **res = malloc(sizeof(int*) * (size_t)intervalsSize);
    int *cols = malloc(sizeof(int) * (size_t)intervalsSize);
    int size = 0;

    if (intervalsSize == 0) {
        *returnSize = 0;
        *returnColumnSizes = cols;
        return res;
    }

    res[size] = malloc(2 * sizeof(int));
    res[size][0] = intervals[0][0];
    res[size][1] = intervals[0][1];
    cols[size] = 2;
    size++;

    for (int i = 1; i < intervalsSize; i++) {
        if (intervals[i][0] <= res[size - 1][1]) {
            if (intervals[i][1] > res[size - 1][1]) res[size - 1][1] = intervals[i][1];
        } else {
            res[size] = malloc(2 * sizeof(int));
            res[size][0] = intervals[i][0];
            res[size][1] = intervals[i][1];
            cols[size] = 2;
            size++;
        }
    }

    *returnSize = size;
    *returnColumnSizes = cols;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

/* 检查合并结果是否与二维期望一致(结果有序) */
static int eq_intervals(int **got, int size, int exp[][2], int en) {
    if (size != en) return 0;
    for (int i = 0; i < size; i++)
        if (got[i][0] != exp[i][0] || got[i][1] != exp[i][1]) return 0;
    return 1;
}

int main(void) {
    int size = 0;
    int *cols = NULL;

    /* 测试1 */
    int i0[] = {1, 3};
    int i1[] = {2, 6};
    int i2[] = {8, 10};
    int i3[] = {15, 18};
    int *m1[4] = {i0, i1, i2, i3};
    int col1[4] = {2, 2, 2, 2};
    int **r = merge(m1, 4, col1, &size, &cols);
    int ex1[][2] = {{1, 6}, {8, 10}, {15, 18}};
    CHECK(eq_intervals(r, size, ex1, 3));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试1通过\n");

    /* 测试2 */
    int j0[] = {1, 4};
    int j1[] = {4, 5};
    int *m2[2] = {j0, j1};
    int col2[2] = {2, 2};
    r = merge(m2, 2, col2, &size, &cols);
    int ex2[][2] = {{1, 5}};
    CHECK(eq_intervals(r, size, ex2, 1));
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
按起始点排序，依次合并重叠区间。

图示：

    intervals = [[1,3], [2,6], [8,10], [15,18]]

    ┌─────────────────────────────────────────┐
    │  排序后: [1,3], [2,6], [8,10], [15,18]│
    │                                          │
    │  [1,3] 和 [2,6]: 2<=3, 合并→[1,6]    │
    │  [1,6] 和 [8,10]: 8>6, 不合并        │
    │  [8,10] 和 [15,18]: 15>10, 不合并    │
    │                                          │
    │  结果: [[1,6], [8,10], [15,18]]       │
    └─────────────────────────────────────────┘

时间复杂度：O(n log n)
空间复杂度：O(n)
*/