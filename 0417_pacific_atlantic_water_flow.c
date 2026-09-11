/*
LeetCode 417. 太平洋大西洋水流问题 (Pacific Atlantic Water Flow)

题目描述：
有一个 m×n 的矩形岛屿与太平洋和大西洋相邻。雨水可以从岛屿边界流入海洋。
返回矩阵中那些既能流到太平洋又能流到大西洋的单元格的坐标。

示例：
输入: heights = [[1,2,2,3,5],[3,2,3,4,4],[2,4,5,3,1],[6,7,1,4,5],[5,1,1,2,4]]
输出: [[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int r, c;
} Cell;

/* 从给定起点集合反向 BFS: 只有 heights[nr][nc] >= heights[r][c] 才可继续(水往高或平处流) */
static void flood(int rows, int cols, int **heights, char *seen, Cell *queue, int qn) {
    for (int i = 0; i < qn; i++) seen[queue[i].r * cols + queue[i].c] = 1;
    int head = 0;
    static const int dr[4] = {0, 1, 0, -1};
    static const int dc[4] = {1, 0, -1, 0};
    while (head < qn) {
        Cell cur = queue[head++];
        int h = heights[cur.r][cur.c];
        for (int k = 0; k < 4; k++) {
            int nr = cur.r + dr[k], nc = cur.c + dc[k];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                !seen[nr * cols + nc] && heights[nr][nc] >= h) {
                seen[nr * cols + nc] = 1;
                queue[qn++] = (Cell){nr, nc};
            }
        }
    }
}

int** pacificAtlantic(int** heights, int heightsSize, int* heightsColSize,
                      int* returnSize, int** returnColumnSizes) {
    int rows = heightsSize;
    int cols = heightsColSize[0];
    if (rows == 0) {
        *returnSize = 0;
        *returnColumnSizes = NULL;
        return NULL;
    }

    char *pac = calloc((size_t)rows * cols, 1);
    char *atl = calloc((size_t)rows * cols, 1);
    Cell *queue = malloc(sizeof(Cell) * (size_t)rows * cols);

    /* 太平洋边界: 上边 + 左边 */
    int pn = 0;
    for (int i = 0; i < rows; i++) queue[pn++] = (Cell){i, 0};
    for (int j = 0; j < cols; j++) queue[pn++] = (Cell){0, j};
    flood(rows, cols, heights, pac, queue, pn);

    /* 大西洋边界: 下边 + 右边 */
    int an = 0;
    for (int i = 0; i < rows; i++) queue[an++] = (Cell){i, cols - 1};
    for (int j = 0; j < cols; j++) queue[an++] = (Cell){rows - 1, j};
    flood(rows, cols, heights, atl, queue, an);

    /* 取交集 */
    int cap = 8;
    int **res = malloc((size_t)cap * sizeof(int*));
    int *cols_out = malloc((size_t)cap * sizeof(int));
    int size = 0;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (pac[r * cols + c] && atl[r * cols + c]) {
                if (size == cap) {
                    cap *= 2;
                    res = realloc(res, (size_t)cap * sizeof(int*));
                    cols_out = realloc(cols_out, (size_t)cap * sizeof(int));
                }
                int *p = malloc(2 * sizeof(int));
                p[0] = r;
                p[1] = c;
                res[size] = p;
                cols_out[size] = 2;
                size++;
            }
        }
    }

    free(pac);
    free(atl);
    free(queue);
    *returnSize = size;
    *returnColumnSizes = cols_out;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int contains(int **res, int size, int r, int c) {
    for (int i = 0; i < size; i++)
        if (res[i][0] == r && res[i][1] == c) return 1;
    return 0;
}

int main(void) {
    int row0[] = {1, 2, 2, 3, 5};
    int row1[] = {3, 2, 3, 4, 4};
    int row2[] = {2, 4, 5, 3, 1};
    int row3[] = {6, 7, 1, 4, 5};
    int row4[] = {5, 1, 1, 2, 4};
    int *grid[5] = {row0, row1, row2, row3, row4};
    int widths[5] = {5, 5, 5, 5, 5};

    int size = 0;
    int *cols = NULL;
    int **r = pacificAtlantic(grid, 5, widths, &size, &cols);
    CHECK(size == 7);
    int expect[7][2] = {{0, 4}, {1, 3}, {1, 4}, {2, 2}, {3, 0}, {3, 1}, {4, 0}};
    for (int i = 0; i < 7; i++) CHECK(contains(r, size, expect[i][0], expect[i][1]));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试通过!\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

从边界反向BFS，太平洋边界和大西洋边界分别扩展，取交集。
*/