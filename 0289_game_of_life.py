"""
LeetCode 289. 生命游戏 (Game of Life)

题目描述：
根据 百度百科，生命游戏，简称为生命，是英国数学家约翰·何顿·康威在 1970 年发明的细胞自动机。
给定一个包含 m × n 个格子的面板，每个格子中的单元格可以是：
- 活着（1）或死了（0）
- 邻居是指其八个方向上相邻的单元格

规则：
1. 如果活细胞周围只有少于两个活邻居，则死亡（模拟人口不足）
2. 如果活细胞周围有两个或三个活邻居，则存活
3. 如果活细胞周围有超过三个活邻居，则死亡（模拟人口过剩）
4. 如果死细胞周围恰好有三个活邻居，则复活（模拟繁殖）

请原地更新面板。

示例：
输入：board = [[0,1,0],[0,0,1],[1,1,1],[0,0,0]]
输出：[[0,0,0],[1,0,1],[0,1,1],[0,1,0]]
"""

from typing import List


class Solution:
    def gameOfLife(self, board: List[List[int]]) -> None:
        m, n = len(board), len(board[0])
        neighbors = [(0,1),(0,-1),(1,0),(-1,0),(1,1),(1,-1),(-1,1),(-1,-1)]

        for i in range(m):
            for j in range(n):
                live_neighbors = 0
                for di, dj in neighbors:
                    ni, nj = i + di, j + dj
                    if 0 <= ni < m and 0 <= nj < n and abs(board[ni][nj]) == 1:
                        live_neighbors += 1

                if board[i][j] == 1 and (live_neighbors < 2 or live_neighbors > 3):
                    board[i][j] = -1  # 1 → 0
                if board[i][j] == 0 and live_neighbors == 3:
                    board[i][j] = 2   # 0 → 1

        for i in range(m):
            for j in range(n):
                if board[i][j] == -1:
                    board[i][j] = 0
                elif board[i][j] == 2:
                    board[i][j] = 1


def test():
    s = Solution()

    # 测试1
    board1 = [[0,1,0],[0,0,1],[1,1,1],[0,0,0]]
    s.gameOfLife(board1)
    assert board1 == [[0,0,0],[1,0,1],[0,1,1],[0,1,0]]
    print("✓ 测试1通过")

    # 测试2
    board2 = [[1,1],[1,0]]
    s.gameOfLife(board2)
    assert board2 == [[1,1],[1,1]]
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
使用额外状态标记。1→0 用 -1 表示，0→1 用 2 表示。
这样可以同时读取旧状态和写入新状态。

图示：

    board = [[0, 1, 0],
             [0, 0, 1],
             [1, 1, 1],
             [0, 0, 0]]

    状态编码：
    - 0: 原来是0，现在还是0 (死→死)
    - 1: 原来是1，现在还是1 (活→活)
    - -1: 原来是1，现在变成0 (活→死)
    - 2: 原来是0，现在变成1 (死→活)

    以 (2,1) 为例：
    ┌─────────────────────────┐
    │  周围邻居：             │
    │  (1,0)=0 (1,1)=0 (1,2)=1│
    │  (2,0)=1       (2,2)=1 │
    │  (3,0)=0 (3,1)=0 (3,2)=0│
    │                         │
    │  活邻居数 = 3           │
    │  当前是1，2<=3<=3       │
    │  结果：存活             │
    └─────────────────────────┘

为什么不用额外空间？
- 直接修改原数组，但保留旧状态信息
- 用正负数区分新旧状态

时间复杂度：O(m × n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
