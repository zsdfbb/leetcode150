/*
LeetCode 57. 插入区间 (Insert Interval)

题目描述：
给你一个 无重叠 的区间列表，按起始点排序。插入一个新区间。
如果有必要，合并重叠的区间。

示例：
输入：intervals = [[1,3],[6,9]], newInterval = [2,5]
输出：[[1,5],[6,9]]
*/
#include <stdio.h>
#include <stdlib.h>

int** insert(int** intervals, int intervalsSize, int* intervalsColSize, int* newInterval, int newIntervalSize, int* returnSize, int** returnColumnSizes) {
    (void)intervalsColSize;
    (void)newIntervalSize;

    int **res = malloc(sizeof(int*) * (size_t)(intervalsSize + 1));
    int *cols = malloc(sizeof(int) * (size_t)(intervalsSize + 1));
    int size = 0;
    int i = 0;

    /* 阶段1: 左边不重叠的区间 */
    while (i < intervalsSize && intervals[i][1] < newInterval[0]) {
        res[size] = malloc(2 * sizeof(int));
        res[size][0] = intervals[i][0];
        res[size][1] = intervals[i][1];
        cols[size] = 2;
        size++;
        i++;
    }

    /* 阶段2: 合并重叠区间 */
    while (i < intervalsSize && intervals[i][0] <= newInterval[1]) {
        if (intervals[i][0] < newInterval[0]) newInterval[0] = intervals[i][0];
        if (intervals[i][1] > newInterval[1]) newInterval[1] = intervals[i][1];
        i++;
    }
    res[size] = malloc(2 * sizeof(int));
    res[size][0] = newInterval[0];
    res[size][1] = newInterval[1];
    cols[size] = 2;
    size++;

    /* 阶段3: 右边不重叠的区间 */
    while (i < intervalsSize) {
        res[size] = malloc(2 * sizeof(int));
        res[size][0] = intervals[i][0];
        res[size][1] = intervals[i][1];
        cols[size] = 2;
        size++;
        i++;
    }

    *returnSize = size;
    *returnColumnSizes = cols;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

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
    int i1[] = {6, 9};
    int *m1[2] = {i0, i1};
    int col1[2] = {2, 2};
    int ni1[] = {2, 5};
    int **r = insert(m1, 2, col1, ni1, 2, &size, &cols);
    int ex1[][2] = {{1, 5}, {6, 9}};
    CHECK(eq_intervals(r, size, ex1, 2));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试1通过\n");

    /* 测试2 */
    int a0[] = {1, 2};
    int a1[] = {3, 5};
    int a2[] = {6, 7};
    int a3[] = {8, 10};
    int a4[] = {12, 16};
    int *m2[5] = {a0, a1, a2, a3, a4};
    int col2[5] = {2, 2, 2, 2, 2};
    int ni2[] = {4, 8};
    r = insert(m2, 5, col2, ni2, 2, &size, &cols);
    int ex2[][2] = {{1, 2}, {3, 10}, {12, 16}};
    CHECK(eq_intervals(r, size, ex2, 3));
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
分三个阶段处理：左边不重叠、中间重叠合并、右边不重叠。

图示：

    intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]]
    newInterval = [4, 8]

    ┌─────────────────────────────────────────┐
    │  阶段1: [1,2] 的 end=2 < 4             │
    │         直接添加到结果                  │
    │                                          │
    │  阶段2: [3,5] 的 start=3 <= 8           │
    │         合并: [min(4,3), max(8,5)]      │
    │              = [3, 8]                   │
    │                                          │
    │  [6,7] 的 start=6 <= 8                  │
    │  合并: [min(3,6), max(8,7)] = [3,8]    │
    │                                          │
    │  [8,10] 的 start=8 <= 8                 │
    │  合并: [min(3,8), max(8,10)] = [3,10]  │
    │                                          │
    │  阶段3: [12,16] 的 start=12 > 10        │
    │         直接添加到结果                  │
    └─────────────────────────────────────────┘

    结果: [[1,2],[3,10],[12,16]]

时间复杂度：O(n)
空间复杂度：O(1)（不算输出）
*/