/*
LeetCode 30. 串联所有单词的子串 (Substring with Concatenation of All Words)

题目描述：
给定一个字符串 s 和一个字符串数组 words。words 中所有字符串长度相同。
s 中的串联子串是指一个包含 words 中所有字符串以任意顺序排列连接起来的子串。
返回所有串联子串的起始索引。

示例：
输入：s = "barfoothefoobarman", words = ["foo","bar"]
输出：[0,9]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 返回 s[pos..pos+wl) 匹配 words 的下标，找不到返回 -1（重复单词返回第一个匹配下标） */
static int match_word(const char *s, int pos, char **words, int n, int wl) {
    for (int t = 0; t < n; t++)
        if (strncmp(s + pos, words[t], (size_t)wl) == 0) return t;
    return -1;
}

int* findSubstring(char* s, char** words, int wordsSize, int* returnSize) {
    int slen = (int)strlen(s);
    int *res = malloc(sizeof(int) * (size_t)(slen + 1));
    int rc = 0;
    *returnSize = 0;

    if (slen == 0 || wordsSize == 0) return res;

    int wl = (int)strlen(words[0]);
    if (wl == 0) return res;

    int n = wordsSize;
    int *need = calloc((size_t)n, sizeof(int));
    int *have = calloc((size_t)n, sizeof(int));

    /* need[t] = words 中与 words[t] 相同的单词总数（重复单词按总数计） */
    for (int t = 0; t < n; t++) {
        int c = 0;
        for (int u = 0; u < n; u++)
            if (strcmp(words[t], words[u]) == 0) c++;
        need[t] = c;
    }

    for (int i = 0; i < wl; i++) {
        for (int t = 0; t < n; t++) have[t] = 0;
        int left = i;
        int count = 0;

        for (int j = i; j + wl <= slen; j += wl) {
            int idx = match_word(s, j, words, n, wl);

            if (idx >= 0) {
                have[idx]++;
                count++;

                while (have[idx] > need[idx]) {
                    int lidx = match_word(s, left, words, n, wl);
                    have[lidx]--;
                    count--;
                    left += wl;
                }

                if (count == n) res[rc++] = left;
            } else {
                for (int t = 0; t < n; t++) have[t] = 0;
                count = 0;
                left = j + wl;
            }
        }
    }

    free(need);
    free(have);
    *returnSize = rc;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int cmp_int(const void *a, const void *b) {
    return (*(const int*)a) - (*(const int*)b);
}

static int eq_sorted(int *a, int na, int *b, int nb) {
    if (na != nb) return 0;
    int *x = malloc(sizeof(int) * (size_t)(na > 0 ? na : 1));
    int *y = malloc(sizeof(int) * (size_t)(nb > 0 ? nb : 1));
    for (int i = 0; i < na; i++) { x[i] = a[i]; y[i] = b[i]; }
    qsort(x, (size_t)na, sizeof(int), cmp_int);
    qsort(y, (size_t)nb, sizeof(int), cmp_int);
    int ok = 1;
    for (int i = 0; i < na; i++) if (x[i] != y[i]) ok = 0;
    free(x);
    free(y);
    return ok;
}

int main(void) {
    int size;

    char *w1[] = {"foo", "bar"};
    int *r = findSubstring("barfoothefoobarman", w1, 2, &size);
    CHECK(eq_sorted(r, size, (int[]){0, 9}, 2));
    free(r);
    printf("✓ 测试1通过: \"barfoothefoobarman\", [\"foo\",\"bar\"] -> [0,9]\n");

    char *w2[] = {"word", "good", "best", "word"};
    r = findSubstring("wordgoodgoodgoodbestword", w2, 4, &size);
    CHECK(size == 0);
    free(r);
    printf("✓ 测试2通过: 无匹配 -> []\n");

    char *w3[] = {"bar", "foo", "the"};
    r = findSubstring("barfoofoobarthefoobarman", w3, 3, &size);
    CHECK(eq_sorted(r, size, (int[]){6, 9, 12}, 3));
    free(r);
    printf("✓ 测试3通过: [6,9,12]\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
固定窗口大小的滑动窗口。窗口大小 = words 总长度。
对每个起始位置检查窗口内的单词是否匹配。

图示：

    s = "barfoothefoobarman", words = ["foo", "bar"]
    word_len = 3, num_words = 2, total_len = 6

    从位置0开始：
    ┌─────────────────────────────────────┐
    │  b a r f o o t h e f o o b a r m a n│
    │  [-----]                            │
    │  "bar" 在 words 中                  │
    │                                      │
    │  [-----]                            │
    │  "foo" 在 words 中                  │
    │  count = 2 = num_words              │
    │  添加索引 0                          │
    └─────────────────────────────────────┘

    从位置9开始：
    ┌─────────────────────────────────────┐
    │  b a r f o o t h e f o o b a r m a n│
    │           [-----]                   │
    │  "foo" 在 words 中                  │
    │                                      │
    │           [-----]                   │
    │  "bar" 在 words 中                  │
    │  count = 2 = num_words              │
    │  添加索引 9                          │
    └─────────────────────────────────────┘

    优化：
    - 由于 word_len 相同，只需尝试 word_len 个起始位置
    - 每个起始位置用滑动窗口检查

时间复杂度：O(n * word_len)
空间复杂度：O(k)，k = words 中不同单词数
*/
