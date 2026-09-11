/*
LeetCode 68. 文本左右对齐 (Text Justification)

题目描述：
给定一个单词数组 words 和一个长度 maxWidth ，重新排版单词，使其成为每行恰好有 maxWidth 个字符，
且左右两端对齐的文本。
你应该使用"贪心算法"放置单词：也就是说，尽可能多地往每行中放置单词。必要时可用空格 ' ' 填充，
使得每行恰好有 maxWidth 个字符。
要求：
1. 一行中的单词之间应使用单个空格分隔。
2. 最后一行：单词之间只用单个空格分隔，不插入额外空格。
3. 倒数第二行及之前的行：单词之间应均匀分配空格。如果某行单词间的空格不能均匀分配，
   则左侧放置的空格数要多于右侧的空格数。

示例：
输入：words = ["This", "is", "an", "example", "of", "text", "justification."], maxWidth = 16
输出：
[
   "This    is    an",
   "example  of text",
   "justification.  "
]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char ** fullJustify(char ** words, int wordsSize, int maxWidth, int* returnSize) {
    int cap = 8;
    char **res = malloc((size_t)cap * sizeof(char*));
    int size = 0;
    int i = 0;

    while (i < wordsSize) {
        /* 第 1 步：确定本行能放下的单词数 [i, j) */
        int line_len = (int)strlen(words[i]);
        int j = i + 1;
        while (j < wordsSize && line_len + 1 + (int)strlen(words[j]) <= maxWidth) {
            line_len += 1 + (int)strlen(words[j]);
            j++;
        }

        int num_words = j - i;
        int total_chars = line_len - (num_words - 1);   /* 各单词长度之和 */
        int num_spaces = maxWidth - total_chars;

        char *line = malloc((size_t)maxWidth + 1);
        int pos = 0;

        if (j == wordsSize || num_words == 1) {
            /* 情况 A：最后一行，或本行只有一个单词 → 左对齐 */
            for (int k = i; k < j; k++) {
                if (k > i) line[pos++] = ' ';
                int wl = (int)strlen(words[k]);
                memcpy(line + pos, words[k], (size_t)wl);
                pos += wl;
            }
            while (pos < maxWidth) line[pos++] = ' ';
        } else {
            /* 情况 B：均匀分配空格（左侧偏多） */
            int slots = num_words - 1;           /* 单词间的空位数 */
            int base = num_spaces / slots;       /* 平均每段空格数 */
            int extra = num_spaces % slots;      /* 左侧多出的"多 1 空格"段数 */
            for (int k = 0; k < slots; k++) {
                int wl = (int)strlen(words[i + k]);
                memcpy(line + pos, words[i + k], (size_t)wl);
                pos += wl;
                int sp = base + (k < extra ? 1 : 0);
                for (int s = 0; s < sp; s++) line[pos++] = ' ';
            }
            int wl = (int)strlen(words[j - 1]);
            memcpy(line + pos, words[j - 1], (size_t)wl);
            pos += wl;
        }
        line[pos] = '\0';

        if (size == cap) {
            cap *= 2;
            res = realloc(res, (size_t)cap * sizeof(char*));
        }
        res[size++] = line;
        i = j;
    }

    *returnSize = size;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static void free_res(char **r, int size) {
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
}

int main(void) {
    int size;
    char **r;

    char *w1[] = {"This", "is", "an", "example", "of", "text", "justification."};
    r = fullJustify(w1, 7, 16, &size);
    CHECK(size == 3);
    const char *e1[] = {"This    is    an", "example  of text", "justification.  "};
    for (int i = 0; i < 3; i++) CHECK((int)strlen(r[i]) == 16 && strcmp(r[i], e1[i]) == 0);
    free_res(r, size);
    printf("✓ 测试1通过: 典型用例\n");

    char *w2[] = {"What", "must", "be", "shall", "be."};
    r = fullJustify(w2, 5, 12, &size);
    CHECK(size == 2);
    const char *e2[] = {"What must be", "shall be.   "};
    for (int i = 0; i < 2; i++) CHECK((int)strlen(r[i]) == 12 && strcmp(r[i], e2[i]) == 0);
    free_res(r, size);
    printf("✓ 测试2通过: 含最后一行场景\n");

    char *w3[] = {"Science", "is", "what", "we", "understand"};
    r = fullJustify(w3, 5, 20, &size);
    CHECK(size == 2);
    const char *e3[] = {"Science  is  what we", "understand          "};
    for (int i = 0; i < 2; i++) CHECK((int)strlen(r[i]) == 20 && strcmp(r[i], e3[i]) == 0);
    free_res(r, size);
    printf("✓ 测试3通过: 末行末尾补空格 + 普通行均匀分配\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
逐行贪心装单词。每一行先决定能装下哪些单词，然后分两种情况拼接：
（1）最后一行或本行只有 1 个单词 → 左对齐，末尾补空格；
（2）普通行 → 把总空格数均匀分到 (n-1) 个间隔，左侧间隔多 1 个空格（如果有余数）。

图示：

    words = ["This", "is", "an", "example", ...], maxWidth = 16

    ┌─────────────────────────────────────────┐
    │  行 1: ["This","is","an"]              │
    │    字母长度 4+2+2 = 8                   │
    │    需补空格 = 16-8 = 8                   │
    │    间隔数 = 2                            │
    │    平均 = 8//2 = 4, 余数 = 0            │
    │    分配: 4 空格 + 4 空格                 │
    │    → "This    is    an"                 │
    │                                         │
    │  行 3 (最后一行): ["justification."]    │
    │    左对齐 → "justification." + " "*2   │
    └─────────────────────────────────────────┘

    空格分配细节（普通行）：
    ┌─────────────────────────────────────────┐
    │  num_spaces = 8, slots = 2             │
    │  base = 4, extra = 0                   │
    │  间隔 0: 4                              │
    │  间隔 1: 4                              │
    └─────────────────────────────────────────┘

时间复杂度：O(n × L)，n 为单词数，L 为 maxWidth（每行拼接 O(L)）。
空间复杂度：O(L)，res 与单行字符串的长度均不超过 maxWidth 的常数倍。
*/