/*
LeetCode 127. 单词接龙 (Word Ladder)

题目描述：
给你两个单词 beginWord 和 endWord 和一个字典 wordList，返回从 beginWord 到 endWord
的最短转换序列中的单词数目。如果不存在这样的转换序列，返回 0。
转换需遵循如下规则：
    每次转换只能改变一个字母。
    转换过程中的中间单词必须是字典 wordList 中的单词。
注意：beginWord 不必是字典里的单词；endWord 必须是字典里的单词。

示例：
输入：beginWord = "hit", endWord = "cog",
     wordList = ["hot","dot","dog","lot","log","cog"]
输出：5
解释：一个最短转换序列是 "hit" -> "hot" -> "dot" -> "dog" -> "cog"，返回长度 5。
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WLEN 16
#define MAX_WORDS 1024

typedef struct {
    char w[MAX_WLEN];
    int depth;
} QItem;

int ladderLength(char* beginWord, char* endWord, char** wordList, int wordListSize) {
    /* endWord 必须在字典中 */
    int end_in = 0;
    for (int i = 0; i < wordListSize; i++)
        if (strcmp(wordList[i], endWord) == 0) { end_in = 1; break; }
    if (!end_in) return 0;

    /* visited 数组记录字典中每个词是否已被访问（用数组+strcmp 模拟集合） */
    int *visited = calloc((size_t)wordListSize, sizeof(int));
    for (int i = 0; i < wordListSize; i++)
        if (strcmp(wordList[i], beginWord) == 0) visited[i] = 1;

    int wlen = (int)strlen(beginWord);
    QItem *q = malloc((size_t)(wordListSize + 1) * sizeof(QItem));
    int head = 0, tail = 0;

    strcpy(q[tail].w, beginWord);
    q[tail].depth = 1;
    tail++;

    while (head < tail) {
        QItem cur = q[head++];
        if (strcmp(cur.w, endWord) == 0) {
            free(visited);
            free(q);
            return cur.depth;
        }

        char buf[MAX_WLEN];
        strcpy(buf, cur.w);
        for (int i = 0; i < wlen; i++) {
            char orig = buf[i];
            for (char c = 'a'; c <= 'z'; c++) {
                if (c == orig) continue;
                buf[i] = c;
                for (int k = 0; k < wordListSize; k++) {
                    if (!visited[k] && strcmp(wordList[k], buf) == 0) {
                        visited[k] = 1; /* 立即标记，防止重复入队 */
                        strcpy(q[tail].w, buf);
                        q[tail].depth = cur.depth + 1;
                        tail++;
                    }
                }
            }
            buf[i] = orig;
        }
    }

    free(visited);
    free(q);
    return 0;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *wl1[] = {"hot","dot","dog","lot","log","cog"};
    CHECK(ladderLength("hit", "cog", wl1, 6) == 5);
    printf("✓ 测试1通过: hit -> ... -> cog = 5\n");

    char *wl2[] = {"hot","dot","dog","lot","log"};
    CHECK(ladderLength("hit", "cog", wl2, 5) == 0);
    printf("✓ 测试2通过: 字典里没有 cog，返回 0\n");

    char *wl3[] = {"a","b","c"};
    CHECK(ladderLength("a", "c", wl3, 3) == 2);
    printf("✓ 测试3通过: a -> c = 2\n");

    char *wl4[] = {"hot","dog"};
    CHECK(ladderLength("hot", "dog", wl4, 2) == 0);
    printf("✓ 测试4通过: 一次只能改一个字母，hot 无法一步到 dog\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
BFS。把每个单词看作图中的一个节点；两节点之间有一条边，当且仅当两单词仅一个字符不同。
从 beginWord 出发做 BFS，第一次访问到 endWord 时的层数即为最短转换长度（包含两端）。

实现技巧：
对当前单词的每一位，依次尝试替换成 26 个字母；若替换后得到的新单词还在字典中，则加入队列，并立即从字典删除以避免重复。
（C 实现用 int 数组 visited[] + strcmp 模拟"字典集合"，命中即标记已访问。）

图示：

    beginWord="hit", endWord="cog"
    wordList = ["hot","dot","dog","lot","log","cog"]

    BFS 搜索树（BFS 层级 = 序列长度）：

    ┌──────────────────────────────────────────┐
    │  Level 1 (长度1): hit                    │
    │      │                                   │
    │  Level 2 (长度2): hot                    │
    │    ├─ Level 3: dot ── lot                │
    │    │              │      │               │
    │    │           Level 4: dog              │
    │    │                   │                │
    │    └────────────────→ cog (长度5)        │
    └──────────────────────────────────────────┘

    逐位替换示意（从 "hit" 出发）:
    ┌──────────────────────────────────────────┐
    │  _it: ait bit cit ... xit yit (zit)     │
    │  h_t: hat hbt hct ... hxt hyt hzt       │
    │  hi_: hia hib hid hie ... hiz           │
    │  在字典中的只有 hot，因此下一层只有 hot  │
    └──────────────────────────────────────────┘

    为何找到 endWord 就直接返回？
    BFS 按层扩展，第一次抵达 endWord 的深度即为最短序列长度。

时间复杂度：O(L × 26 × N) — L 为单词长度，N 为字典大小
空间复杂度：O(N) — 字典 + 队列
*/