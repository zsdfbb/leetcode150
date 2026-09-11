/*
LeetCode 211. 添加与搜索单词 - 数据结构设计 (Design Add and Search Words Data Structure)

题目描述：
请你设计一个数据结构，支持添加新单词和查找字符串是否与之前添加的字符串匹配。
实现 WordDictionary 类：添加单词和搜索单词。

示例：
输入：["WordDictionary","addWord","addWord","addWord","search","search","search","search"]
     [[],["bad"],["dad"],["mad"],["pad"],["bad"],[".ad"],["b.."]]
输出：[null,null,null,null,false,true,true,true]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET 26

typedef struct WordDictionary {
    struct WordDictionary *next[ALPHABET];
    int is_end;
} WordDictionary;

static WordDictionary* node_create(void) {
    return calloc(1, sizeof(WordDictionary));
}

WordDictionary* wordDictionaryCreate(void) {
    return node_create();
}

void wordDictionaryAddWord(WordDictionary* obj, char* word) {
    WordDictionary *node = obj;
    for (int i = 0; word[i] != '\0'; i++) {
        int c = word[i] - 'a';
        if (!node->next[c]) node->next[c] = node_create();
        node = node->next[c];
    }
    node->is_end = 1;
}

/* 递归搜索：遇到 '.' 遍历所有子节点做 DFS */
static int dfs(WordDictionary *node, char *word, int pos) {
    if (word[pos] == '\0') return node->is_end;

    char ch = word[pos];
    if (ch == '.') {
        for (int i = 0; i < ALPHABET; i++) {
            if (node->next[i] && dfs(node->next[i], word, pos + 1)) {
                return 1;
            }
        }
        return 0;
    }

    int c = ch - 'a';
    if (!node->next[c]) return 0;
    return dfs(node->next[c], word, pos + 1);
}

int wordDictionarySearch(WordDictionary* obj, char* word) {
    return dfs(obj, word, 0);
}

void wordDictionaryFree(WordDictionary* obj) {
    if (!obj) return;
    for (int i = 0; i < ALPHABET; i++) wordDictionaryFree(obj->next[i]);
    free(obj);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    WordDictionary *wd = wordDictionaryCreate();
    wordDictionaryAddWord(wd, "bad");
    wordDictionaryAddWord(wd, "dad");
    wordDictionaryAddWord(wd, "mad");

    CHECK(wordDictionarySearch(wd, "pad") == 0);
    printf("✓ 测试1通过\n");

    CHECK(wordDictionarySearch(wd, "bad") == 1);
    printf("✓ 测试2通过\n");

    CHECK(wordDictionarySearch(wd, ".ad") == 1);
    printf("✓ 测试3通过\n");

    CHECK(wordDictionarySearch(wd, "b..") == 1);
    printf("✓ 测试4通过\n");

    wordDictionaryFree(wd);
    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
前缀树 + DFS。遇到 '.' 时递归搜索所有可能的子节点。

图示：

    addWord("bad"), addWord("dad"), addWord("mad")

    ┌─────────────────────────────────────────┐
    │  trie = {                              │
    │    'b': {'a': {'d': {'#': True}}},     │
    │    'd': {'a': {'d': {'#': True}}},     │
    │    'm': {'a': {'d': {'#': True}}},     │
    │  }                                      │
    │                                          │
    │  search(".ad"):                         │
    │  '.' 匹配 'b','d','m'                  │
    │  'a' 都有 → 'd' 都有 → '#' 存在       │
    │  返回 True                              │
    └─────────────────────────────────────────┘

时间复杂度：add O(L), search O(26^L) 最坏情况
空间复杂度：O(N × L)
*/