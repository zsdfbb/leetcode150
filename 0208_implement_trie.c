/*
LeetCode 208. 实现 Trie (前缀树) (Implement Trie)

题目描述：
Trie（前缀树）是一种树形数据结构，用于高效地存储和检索字符串数据集中的键。
实现 Trie 类：
- Trie() 初始化前缀树对象
- void insert(String word) 将字符串 word 插入前缀树
- boolean search(String word) 返回字符串 word 是否在前缀树中
- boolean startsWith(String prefix) 返回是否有以 prefix 为前缀的字符串

示例：
输入：["Trie","insert","search","search","startsWith","insert","search"]
     [[],["apple"],["apple"],["app"],["app"],["app"],["app"]]
输出：[null,null,true,false,true,null,true]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET 26

typedef struct TrieNode {
    struct TrieNode *next[ALPHABET];
    int is_end;
} TrieNode;

static TrieNode* node_create(void) {
    TrieNode *n = calloc(1, sizeof(TrieNode));
    return n;
}

TrieNode* trieCreate(void) {
    return node_create();
}

void trieInsert(TrieNode* obj, char* word) {
    TrieNode *node = obj;
    for (int i = 0; word[i] != '\0'; i++) {
        int c = word[i] - 'a';
        if (!node->next[c]) node->next[c] = node_create();
        node = node->next[c];
    }
    node->is_end = 1;
}

int trieSearch(TrieNode* obj, char* word) {
    TrieNode *node = obj;
    for (int i = 0; word[i] != '\0'; i++) {
        int c = word[i] - 'a';
        if (!node->next[c]) return 0;
        node = node->next[c];
    }
    return node->is_end;
}

int trieStartsWith(TrieNode* obj, char* prefix) {
    TrieNode *node = obj;
    for (int i = 0; prefix[i] != '\0'; i++) {
        int c = prefix[i] - 'a';
        if (!node->next[c]) return 0;
        node = node->next[c];
    }
    return 1;
}

void trieFree(TrieNode* obj) {
    if (!obj) return;
    for (int i = 0; i < ALPHABET; i++) trieFree(obj->next[i]);
    free(obj);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    TrieNode *trie = trieCreate();

    trieInsert(trie, "apple");
    CHECK(trieSearch(trie, "apple") == 1);
    printf("✓ 测试1: search('apple') = True\n");

    CHECK(trieSearch(trie, "app") == 0);
    printf("✓ 测试2: search('app') = False\n");

    CHECK(trieStartsWith(trie, "app") == 1);
    printf("✓ 测试3: startsWith('app') = True\n");

    trieInsert(trie, "app");
    CHECK(trieSearch(trie, "app") == 1);
    printf("✓ 测试4: search('app') = True\n");

    trieFree(trie);
    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
前缀树。每个节点存储一个字符，从根到当前节点的路径构成一个字符串。

图示：

    insert("apple"), insert("app")

    Trie 结构：
    ┌─────────────────────────────────────────┐
    │              root                       │
    │               │                         │
    │               a                         │
    │               │                         │
    │               p                         │
    │               │                         │
    │               p                         │
    │              / \                        │
    │             l   (end)                   │
    │             │                           │
    │             e                           │
    │             (end)                       │
    └─────────────────────────────────────────┘

    search("apple"): a→p→p→l→e, is_end=True ✓
    search("app"): a→p→p, is_end=True ✓
    startsWith("app"): a→p→p 存在 ✓

时间复杂度：insert/search/startsWith 都是 O(m)，m 是单词长度
空间复杂度：O(总字符数)
*/