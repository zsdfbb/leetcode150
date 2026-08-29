"""
LeetCode 130. 被围绕的区域 (Surrounded Regions)

题目描述：
给你一个 m x n 的矩阵 board，由字符 'X' 和 'O' 组成。
找到所有被 'X' 围绕的区域，并将这些区域里所有的 'O' 用 'X' 填充。

示例：
输入：board = [["X","X","X","X"],["X","O","O","X"],["X","X","O","X"],["X","O","X","X"]]
输出：[["X","X","X","X"],["X","X","X","X"],["X","X","X","X"],["X","O","X","X"]]
"""

from typing import List
from collections import deque


class Solution:
    def solve(self, board: List[List[str]]) -> None:
        if not board or not board[0]:
            return

        rows, cols = len(board), len(board[0])

        def bfs(r, c):
            queue = deque([(r, c)])
            board[r][c] = 'E'
            while queue:
                row, col = queue.popleft()
                for dr, dc in [(0,1),(0,-1),(1,0),(-1,0)]:
                    nr, nc = row + dr, col + dc
                    if 0 <= nr < rows and 0 <= nc < cols and board[nr][nc] == 'O':
                        board[nr][nc] = 'E'
                        queue.append((nr, nc))

        for i in range(rows):
            if board[i][0] == 'O':
                bfs(i, 0)
            if board[i][cols-1] == 'O':
                bfs(i, cols-1)
        for j in range(cols):
            if board[0][j] == 'O':
                bfs(0, j)
            if board[rows-1][j] == 'O':
                bfs(rows-1, j)

        for i in range(rows):
            for j in range(cols):
                if board[i][j] == 'O':
                    board[i][j] = 'X'
                elif board[i][j] == 'E':
                    board[i][j] = 'O'


def test():
    s = Solution()
    board = [["X","X","X","X"],["X","O","O","X"],["X","X","O","X"],["X","O","X","X"]]
    s.solve(board)
    assert board == [["X","X","X","X"],["X","X","X","X"],["X","X","X","X"],["X","O","X","X"]]
    print("✓ 测试通过!")


"""
===== 思路讲解 =====

从边界开始BFS，将未被围绕的'O'标记为'E'，最后'O'变'X'，'E'变'O'。
"""

if __name__ == "__main__":
    test()
