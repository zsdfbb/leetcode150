"""
LeetCode 212. 单词搜索 II (Word Search II)

题目描述：
给你一个 m x n 二维字符网格 board 和一个字符串数组 words。
找出所有同时在网格中出现的单词。单词必须按照相邻字母的顺序构成。

示例：
输入：board = [["o","a","a","n"],["e","t","a","e"],["i","h","k","r"],["i","f","l","v"]],
     words = ["oath","pea","eat","rain"]
输出：["eat","oath"]
"""

from typing import List


class Solution:
    def findWords(self, board: List[List[str]], words: List[str]) -> List[str]:
        trie = {}
        for word in words:
            node = trie
            for char in word:
                if char not in node:
                    node[char] = {}
                node = node[char]
            node['#'] = word

        rows, cols = len(board), len(board[0])
        result = []

        def dfs(r, c, node):
            if '#' in node:
                result.append(node['#'])
                del node['#']

            if r < 0 or r >= rows or c < 0 or c >= cols:
                return

            char = board[r][c]
            if char not in node:
                return

            board[r][c] = '#'
            for dr, dc in [(0,1),(0,-1),(1,0),(-1,0)]:
                dfs(r+dr, c+dc, node[char])
            board[r][c] = char

            if not node[char]:
                del node[char]

        for i in range(rows):
            for j in range(cols):
                dfs(i, j, trie)

        return result


def test():
    s = Solution()
    board = [["o","a","a","n"],["e","t","a","e"],["i","h","k","r"],["i","f","l","v"]]
    result = sorted(s.findWords(board, ["oath","pea","eat","rain"]))
    assert result == ["eat","oath"]
    print("✓ 测试1通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
Trie + DFS回溯。将所有单词构建成前缀树，然后在网格中搜索。

图示：

    words = ["oath", "pea", "eat", "rain"]

    ┌─────────────────────────────────────────┐
    │  构建Trie:                             │
    │  o → a → t → h (#)                    │
    │  p → e → a (#)                         │
    │  e → a → t (#)                         │
    │  r → a → i → n (#)                     │
    │                                          │
    │  在网格中搜索：                         │
    │  o → a → t → h ✓ (找到"oath")         │
    │  e → a → t ✓ (找到"eat")              │
    └─────────────────────────────────────────┘

时间复杂度：O(M × N × 4 × 3^L)，L是最长单词长度
空间复杂度：O(N)，N是所有单词字符总数
"""

if __name__ == "__main__":
    test()
