/*
LeetCode 909. 蛇梯棋 (Snakes and Ladders)

题目描述：
给你一个大小为 n x n 的棋盘，按照以下规则布置蛇和梯子：
棋盘上有编号从 1 到 n² 的方格，从左下角开始每一行交替方向递增编号
（例如：第一行从左往右，第二行从右往左，第三行又从左往右 ...）。
玩家从 1 号方格出发，每一步按掷骰子的点数前进对应的步数，
自动停到 board[r][c] 中记录的方格（蛇/梯子直接跳到目标方格）。
若超出棋盘则该步无效。请返回到达 n² 号方格所需的最少掷骰次数；若无法到达则返回 -1。

示例：
输入：board = [
  [-1,-1,-1,-1,-1,-1],
  [-1,-1,-1,-1,-1,-1],
  [-1,-1,-1,-1,-1,-1],
  [-1,-1,-1,-1,-1,-1],
  [-1,-1,-1,-1,-1,-1],
  [-1,-1,-1,-1,-1,-1]
]
输出：1（从 1 掷 36 直接到 36）

输入：board = [
  [-1,-1],
  [-1, 3]
]
输出：1（从 1 掷 1 到 2，再通过梯子跳到 3）
*/
#include <stdio.h>
#include <stdlib.h>

/* 将编号 s (1-based) 转换为棋盘坐标 (r, c)，编号 1 在左下角 */
static void pos_to_rc(int n, int s, int *r, int *c) {
    int rr = (n - 1) - (s - 1) / n;
    int offset = (s - 1) % n;
    int cc;
    if (((n - 1) - rr) % 2 == 0) { /* 从底往上的偶数行 → 从左往右 */
        cc = offset;
    } else {                       /* 奇数行 → 从右往左 */
        cc = n - 1 - offset;
    }
    *r = rr;
    *c = cc;
}

int snakesAndLadders(int **board, int boardSize, int *boardColSize) {
    (void)boardColSize;
    int n = boardSize;
    int cells = n * n;

    int *visited = calloc((size_t)cells + 1, sizeof(int));
    int *queue_val = malloc(((size_t)cells + 1) * sizeof(int));
    int *queue_step = malloc(((size_t)cells + 1) * sizeof(int));
    int head = 0, tail = 0;

    queue_val[tail] = 1;
    queue_step[tail] = 0;
    tail++;
    visited[1] = 1;

    while (head < tail) {
        int cur = queue_val[head];
        int steps = queue_step[head];
        head++;

        if (cur == cells) {
            free(visited);
            free(queue_val);
            free(queue_step);
            return steps;
        }

        for (int dice = 1; dice <= 6; dice++) {
            int nxt = cur + dice;
            if (nxt > cells) continue;

            int r, c;
            pos_to_rc(n, nxt, &r, &c);
            if (board[r][c] != -1) nxt = board[r][c];

            if (!visited[nxt]) {
                visited[nxt] = 1;
                queue_val[tail] = nxt;
                queue_step[tail] = steps + 1;
                tail++;
            }
        }
    }

    free(visited);
    free(queue_val);
    free(queue_step);
    return -1;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1: 6×6 全 -1 → 6 */
    int b1[6][6] = {
        {-1,-1,-1,-1,-1,-1},
        {-1,-1,-1,-1,-1,-1},
        {-1,-1,-1,-1,-1,-1},
        {-1,-1,-1,-1,-1,-1},
        {-1,-1,-1,-1,-1,-1},
        {-1,-1,-1,-1,-1,-1},
    };
    int *rows1[6] = {b1[0], b1[1], b1[2], b1[3], b1[4], b1[5]};
    CHECK(snakesAndLadders(rows1, 6, NULL) == 6);
    printf("✓ 测试1通过: 6x6 空棋盘，每次骰 6，需 6 步\n");

    /* 测试2: 2×2 含梯子 → 1 */
    int b2[2][2] = {{-1, -1}, {-1, 3}};
    int *rows2[2] = {b2[0], b2[1]};
    CHECK(snakesAndLadders(rows2, 2, NULL) == 1);
    printf("✓ 测试2通过: 2x2 含梯子 → 1\n");

    /* 测试3: LeetCode 经典用例 → 4 */
    int b3[6][6] = {
        {-1,-1,-1,-1,-1,-1},
        {-1,-1,-1,-1,-1,-1},
        {-1,-1,-1,-1,-1,-1},
        {-1,35,-1,-1,13,-1},
        {-1,-1,-1,-1,-1,-1},
        {-1,-1,15,-1,-1,-1},
    };
    int *rows3[6] = {b3[0], b3[1], b3[2], b3[3], b3[4], b3[5]};
    CHECK(snakesAndLadders(rows3, 6, NULL) == 4);
    printf("✓ 测试3通过: 6x6 含蛇梯 → 4\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
BFS。每个棋盘方格视为图中的一个节点；从当前方格 x，可通过一次掷骰子到达 x+1..x+6 中的任一方格
（若该方格有蛇/梯子则直接跳到目标方格）。BFS 层数即最小掷骰次数。

关键点：编号 s → 坐标 (r, c) 的转换。
棋盘编号规则：
    第 1 行（最底行）从左到右 1..n
    第 2 行（次底行）从右到左 n+1..2n
    第 3 行再次从左到右 2n+1..3n
    ...

转换公式（行号 r 从上往下递增，列号 c 从左往右递增）：
    r = (n - 1) - (s - 1) // n
    offset = (s - 1) % n
    若从底往上是偶数行(0,2,4...) → 从左往右: c = offset
    若从底往上是奇数行(1,3,5...) → 从右往左: c = n - 1 - offset

图示：

    编号布局示例（n = 5）：

    ┌──────────────────────────────────────────┐
    │  编号布局（自顶向下显示）:                │
    │                                          │
    │   25  24  23  22  21    ← 第5行 从右到左│
    │   20  19  18  17  16    ← 第4行 从左到右│
    │   15  14  13  12  11    ← 第3行 从右到左│
    │   10   9   8   7   6    ← 第2行 从左到右│
    │    5   4   3   2   1    ← 第1行 从右到左│
    └──────────────────────────────────────────┘

    编号 → (r, c) 转换示意（n=5）:
    ┌──────────────────────────────────────────┐
    │  s=1:  r=4, c=0                          │
    │  s=5:  r=4, c=4                          │
    │  s=6:  r=3, c=0  (从左到右，新一行起点) │
    │  s=7:  r=3, c=1                          │
    │  s=10: r=3, c=4                          │
    │  s=11: r=2, c=4  (从右到左，新一行)     │
    │  s=15: r=2, c=0                          │
    │  s=16: r=1, c=0                          │
    └──────────────────────────────────────────┘

    BFS 过程（n=6，含蛇梯）：
    ┌──────────────────────────────────────────┐
    │  step 0: {1}                             │
    │  step 1: {2..7}（按 board 跳转）        │
    │  step 2: step1 邻居未访问集合            │
    │  ... 直到 n*n = 36                       │
    └──────────────────────────────────────────┘

    蛇/梯子跳转示例：
    ┌──────────────────────────────────────────┐
    │  若 board[r][c] = -1 → 留在 nxt          │
    │  否则 nxt = board[r][c]（直接跳过去）   │
    └──────────────────────────────────────────┘

时间复杂度：O(n²) — 每个方格最多入队一次
空间复杂度：O(n²) — visited + 队列
*/