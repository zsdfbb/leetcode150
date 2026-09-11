/*
LeetCode 452. 用最少数量的箭引爆气球 (Minimum Number of Arrows to Burst Balloons)

题目描述：
在坐标系中有一些气球，给你一个数组 points，其中 points[i] = [x_start, x_end] 表示直径在 x_start 和 x_end 之间的气球。
射一支箭沿着 x 轴从某点垂直向上，可以引爆 x 坐标在直径范围内的所有气球。
返回引爆所有气球所需的最小箭数。

示例：
输入：points = [[10,16],[2,8],[1,6],[7,12]]
输出：2
*/
#include <stdio.h>
#include <stdlib.h>

static int cmp_by_end(const void *a, const void *b) {
    int x = (*(int *const *)a)[1];
    int y = (*(int *const *)b)[1];
    return (x > y) - (x < y);
}

int findMinArrowShots(int **points, int pointsSize, int *pointsColSize) {
    (void)pointsColSize;
    if (pointsSize == 0) return 0;

    qsort(points, (size_t)pointsSize, sizeof(int *), cmp_by_end);

    int arrows = 1;
    int end = points[0][1];
    for (int i = 1; i < pointsSize; i++) {
        if (points[i][0] > end) {
            arrows++;
            end = points[i][1];
        }
    }
    return arrows;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1 */
    int p1[4][2] = {{10,16},{2,8},{1,6},{7,12}};
    int *rows1[4] = {p1[0], p1[1], p1[2], p1[3]};
    CHECK(findMinArrowShots(rows1, 4, NULL) == 2);
    printf("✓ 测试1通过\n");

    /* 测试2 */
    int p2[4][2] = {{1,2},{3,4},{5,6},{7,8}};
    int *rows2[4] = {p2[0], p2[1], p2[2], p2[3]};
    CHECK(findMinArrowShots(rows2, 4, NULL) == 4);
    printf("✓ 测试2通过\n");

    /* 测试3 */
    int p3[4][2] = {{1,2},{2,3},{3,4},{4,5}};
    int *rows3[4] = {p3[0], p3[1], p3[2], p3[3]};
    CHECK(findMinArrowShots(rows3, 4, NULL) == 2);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
按结束位置排序，尽量一支箭引爆更多气球。

图示：

    points = [[10,16],[2,8],[1,6],[7,12]]

    按结束位置排序：[[1,6],[2,8],[7,12],[10,16]]

    ┌─────────────────────────────────────────┐
    │  第1支箭：在 x=6 处发射               │
    │  引爆 [1,6] 和 [2,8]（有重叠）         │
    │                                          │
    │  [1,6]   [2,8]                         │
    │  ──────  ──────                        │
    │     ↑                                   │
    │    箭                                  │
    │                                          │
    │  第2支箭：在 x=12 处发射               │
    │  引爆 [7,12] 和 [10,16]（有重叠）      │
    │                                          │
    │        [7,12]    [10,16]               │
    │        ──────    ──────                │
    │              ↑                          │
    │             箭                          │
    └─────────────────────────────────────────┘

    总共需要 2 支箭

为什么按结束位置排序？
- 尽可能晚地射箭，可以引爆更多后续气球
- 贪心策略

时间复杂度：O(n log n)
空间复杂度：O(1)
*/