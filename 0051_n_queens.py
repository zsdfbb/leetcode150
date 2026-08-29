"""
LeetCode 51. N 皇后 (N-Queens)

题目描述：
按照国际象棋的规则，皇后可以攻击与之处在同一行或同一列或同一斜线上的棋子。
n 皇后问题研究的是如何将 n 个皇后放置在 n×n 的棋盘上，并且使皇后彼此之间不能相互攻击。
给定一个整数 n，返回所有不同的解决方案。

示例：
输入：n = 4
输出：[[".Q..","...Q","Q...","..Q."],["..Q.","Q...","...Q",".Q.."]]
"""

from typing import List


class Solution:
    def solveNQueens(self, n: int) -> List[List[str]]:
        result = []
        cols = set()
        pos_diag = set()
        neg_diag = set()
        board = [['.'] * n for _ in range(n)]

        def backtrack(row):
            if row == n:
                result.append([''.join(r) for r in board])
                return
            for col in range(n):
                if col in cols or row + col in pos_diag or row - col in neg_diag:
                    continue
                cols.add(col)
                pos_diag.add(row + col)
                neg_diag.add(row - col)
                board[row][col] = 'Q'
                backtrack(row + 1)
                cols.remove(col)
                pos_diag.remove(row + col)
                neg_diag.remove(row - col)
                board[row][col] = '.'

        backtrack(0)
        return result


def test():
    s = Solution()
    result = s.solveNQueens(4)
    assert len(result) == 2
    print("✓ 测试1通过")
    result = s.solveNQueens(1)
    assert len(result) == 1
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

回溯法，用集合记录已占用的列和对角线。
"""

if __name__ == "__main__":
    test()
