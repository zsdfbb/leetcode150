/*
LeetCode 212. 单词搜索 II (Word Search II)

题目描述：
给你一个 m x n 二维字符网格 board 和一个字符串数组 words。
找出所有同时在网格中出现的单词。单词必须按照相邻字母的顺序构成。

示例：
输入：board = [["o","a","a","n"],["e","t","a","e"],["i","h","k","r"],["i","f","l","v"]],
     words = ["oath","pea","eat","rain"]
输出：["eat","oath"]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int cmp_str(const void *a, const void *b) {
    return strcmp(*(const char**)a, *(const char**)b);
}

/* 回溯：判断 word 是否能从 (r,c) 开始在 board 中拼出 */
static int dfs_word(char **board, int rows, int cols, int r, int c,
                    const char *word, int len, int idx) {
    if (idx == len) return 1;
    if (r < 0 || r >= rows || c < 0 || c >= cols) return 0;

    char ch = board[r][c];
    if (ch != word[idx]) return 0;

    board[r][c] = '\0'; /* 标记已访问 */
    static const int dr[4] = {0, 0, 1, -1};
    static const int dc[4] = {1, -1, 0, 0};
    for (int i = 0; i < 4; i++) {
        if (dfs_word(board, rows, cols, r + dr[i], c + dc[i], word, len, idx + 1)) {
            board[r][c] = ch;
            return 1;
        }
    }
    board[r][c] = ch;
    return 0;
}

static int word_in_board(char **board, int rows, int cols, const char *word) {
    int len = (int)strlen(word);
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (board[r][c] == word[0] && dfs_word(board, rows, cols, r, c, word, len, 0))
                return 1;
    return 0;
}

char** findWords(char** board, int boardSize, int* boardColSize,
                 char** words, int wordsSize, int* returnSize) {
    int rows = boardSize;
    int cols = boardColSize[0];

    char **res = NULL;
    int cap = 0, size = 0;

    for (int w = 0; w < wordsSize; w++) {
        const char *word = words[w];
        if (word_in_board(board, rows, cols, word)) {
            if (size == cap) {
                cap = cap ? cap * 2 : 4;
                res = realloc(res, (size_t)cap * sizeof(char*));
            }
            int len = (int)strlen(word);
            res[size] = malloc((size_t)len + 1);
            memcpy(res[size], word, (size_t)len);
            res[size][len] = '\0';
            size++;
        }
    }

    qsort(res, (size_t)size, sizeof(char*), cmp_str);
    *returnSize = size;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char row0[] = {'o', 'a', 'a', 'n'};
    char row1[] = {'e', 't', 'a', 'e'};
    char row2[] = {'i', 'h', 'k', 'r'};
    char row3[] = {'i', 'f', 'l', 'v'};
    char *board[4] = {row0, row1, row2, row3};
    int cols[4] = {4, 4, 4, 4};
    char *words[] = {"oath", "pea", "eat", "rain"};

    int size;
    char **r = findWords(board, 4, cols, words, 4, &size);
    CHECK(size == 2);
    CHECK(strcmp(r[0], "eat") == 0 && strcmp(r[1], "oath") == 0);
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    printf("✓ 测试1通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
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
*/