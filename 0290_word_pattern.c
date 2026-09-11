/*
LeetCode 290. 单词规律 (Word Pattern)

题目描述：
给定一种规律 pattern 和一个字符串 s，判断 s 是否遵循相同的规律。
这里的规律指完全匹配，即 pattern 中的每个字母对应 s 中的一个单词。

示例：
输入: pattern = "abba", s = "dog cat cat dog"
输出: true
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int wordPattern(char* pattern, char* s) {
    int n = (int)strlen(pattern);

    /* strtok 会修改字符串，因此先复制一份再分割（不允许动输入串） */
    char *buf = malloc(strlen(s) + 1);
    strcpy(buf, s);

    char *tokens[512];
    int nt = 0;
    char *p = strtok(buf, " ");
    while (p && nt < 512) {
        tokens[nt++] = p;
        p = strtok(NULL, " ");
    }

    if (nt != n) {
        free(buf);
        return 0;
    }

    /* char -> word 映射（pattern 中每个字母对应一个单词指针） */
    char *char_to_word[128];
    for (int i = 0; i < 128; i++) char_to_word[i] = NULL;

    for (int i = 0; i < n; i++) {
        unsigned char c = (unsigned char)pattern[i];
        char *w = tokens[i];

        if (char_to_word[c] != NULL) {
            if (strcmp(char_to_word[c], w) != 0) {
                free(buf);
                return 0;
            }
        } else {
            /* 检查该单词是否已被映射到另一个字母（双向映射一致性） */
            for (int j = 0; j < 128; j++) {
                if (char_to_word[j] != NULL && strcmp(char_to_word[j], w) == 0) {
                    free(buf);
                    return 0;
                }
            }
            char_to_word[c] = w;
        }
    }

    free(buf);
    return 1;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(wordPattern("abba", "dog cat cat dog") == 1);
    printf("✓ 测试1通过: \"abba\" 匹配 \"dog cat cat dog\"\n");

    CHECK(wordPattern("abba", "dog cat cat fish") == 0);
    printf("✓ 测试2通过: 不匹配\n");

    CHECK(wordPattern("aaaa", "dog cat cat dog") == 0);
    printf("✓ 测试3通过: 长度相同但不匹配\n");

    CHECK(wordPattern("abba", "dog") == 0);
    printf("✓ 测试4通过: 长度不同\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
与同构字符串类似，建立字母和单词之间的双向映射。

图示：

    pattern = "abba", s = "dog cat cat dog"

    ┌─────────────────────────────┐
    │  a → dog                    │
    │  b → cat                    │
    │  b → cat (一致)             │
    │  a → dog (一致)             │
    │                             │
    │  双向映射一致 ✓             │
    └─────────────────────────────┘

    pattern = "abba", s = "dog cat cat fish"

    ┌─────────────────────────────┐
    │  a → dog                    │
    │  b → cat                    │
    │  b → cat (一致)             │
    │  a → fish (冲突！a之前是dog)│
    └─────────────────────────────┘

    实现说明：先按空格分割 s 得到单词数组 tokens，然后用
    char_to_word[128] 存字母→单词，并在建立新映射时反向检查
    单词是否已被其它字母占用，保证一一对应的双向性。

时间复杂度：O(n)
空间复杂度：O(k)，k = pattern 中不同字符数
*/