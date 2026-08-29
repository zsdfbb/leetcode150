"""
LeetCode 79. 单词搜索 (Word Search)

题目描述：
给定一个 m x n 二维字符网格 board 和一个字符串 word。
如果 word 存在于网格中，返回 true；否则返回 false。

示例：
输入：board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCCED"
输出：true
"""

from typing import List


class Solution:
    def exist(self, board: List[List[str]], word: str) -> bool:
        rows, cols = len(board), len(board[0])

        def dfs(r, c, index):
            if index == len(word):
                return True
            if r < 0 or r >= rows or c < 0 or c >= cols or board[r][c] != word[index]:
                return False

            temp = board[r][c]
            board[r][c] = '#'
            found = (dfs(r+1, c, index+1) or dfs(r-1, c, index+1) or
                    dfs(r, c+1, index+1) or dfs(r, c-1, index+1))
            board[r][c] = temp
            return found

        for i in range(rows):
            for j in range(cols):
                if dfs(i, j, 0):
                    return True
        return False


def test():
    s = Solution()
    board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]]
    assert s.exist(board, "ABCCED") == True
    print("✓ 测试1通过")
    assert s.exist(board, "SEE") == True
    print("✓ 测试2通过")
    assert s.exist(board, "ABCB") == False
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

DFS+回溯，标记已访问单元格，尝试四个方向。
"""

if __name__ == "__main__":
    test()
