/*
LeetCode 49. 字母异位词分组 (Group Anagrams)

题目描述：
给你一个字符串数组，请你将字母异位词组合在一起。可以按任意顺序返回结果。
字母异位词是由重新排列源单词的所有字母得到的一个新单词。

示例：
输入：strs = ["eat","tea","tan","ate","nat","bat"]
输出：[["bat"],["nat","tan"],["ate","eat","tea"]]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 开放寻址哈希表: 以 26 字母计数签名(sig) 为键, 值为分组下标 */
typedef struct {
    unsigned char sig[26];
    int used;
    int group;
} Entry;

typedef struct {
    Entry *entries;
    int cap;
} SigMap;

static unsigned hash_sig(const unsigned char *sig, int cap) {
    unsigned h = 0;
    for (int i = 0; i < 26; i++) h = h * 31 + sig[i];
    return h % (unsigned)cap;
}

static int map_get(const SigMap *m, const unsigned char *sig, int *group) {
    unsigned h = hash_sig(sig, m->cap);
    for (int k = 0; k < m->cap; k++) {
        const Entry *e = &m->entries[(h + (unsigned)k) % (unsigned)m->cap];
        if (!e->used) return 0;
        if (memcmp(e->sig, sig, 26) == 0) {
            *group = e->group;
            return 1;
        }
    }
    return 0;
}

static void map_set(SigMap *m, const unsigned char *sig, int group) {
    unsigned h = hash_sig(sig, m->cap);
    while (m->entries[h].used) h = (h + 1) % (unsigned)m->cap;
    memcpy(m->entries[h].sig, sig, 26);
    m->entries[h].used = 1;
    m->entries[h].group = group;
}

/* 把字符串 s 追加到第 g 个分组 */
static void group_append(char ***groups, int *sizes, int *caps, int g, char *s) {
    if (sizes[g] == caps[g]) {
        caps[g] = caps[g] ? caps[g] * 2 : 4;
        groups[g] = realloc(groups[g], sizeof(char*) * (size_t)caps[g]);
    }
    groups[g][sizes[g]++] = s;
}

char*** groupAnagrams(char** strs, int strsSize, int* returnSize, int** returnColumnSizes) {
    SigMap map;
    map.cap = strsSize * 2 + 1;
    map.entries = calloc((size_t)map.cap, sizeof(Entry));

    char ***groups = calloc((size_t)strsSize, sizeof(char**));
    int *sizes = calloc((size_t)strsSize, sizeof(int));
    int *caps = calloc((size_t)strsSize, sizeof(int));
    int group_count = 0;

    for (int i = 0; i < strsSize; i++) {
        unsigned char sig[26] = {0};
        for (char *p = strs[i]; *p; p++) sig[(unsigned char)*p - 'a']++;
        int g;
        if (map_get(&map, sig, &g)) {
            group_append(groups, sizes, caps, g, strs[i]);
        } else {
            map_set(&map, sig, group_count);
            group_append(groups, sizes, caps, group_count, strs[i]);
            group_count++;
        }
    }

    free(map.entries);
    *returnSize = group_count;
    int *cols = malloc(sizeof(int) * (size_t)group_count);
    for (int i = 0; i < group_count; i++) cols[i] = sizes[i];
    *returnColumnSizes = cols;
    return groups;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int cmp_str(const void *a, const void *b) {
    return strcmp(*(const char**)a, *(const char**)b);
}

/* 检查 got 中是否存在与 exp(已排序) 完全相同的一组 */
static int contains_group(char ***got, int *got_cols, int gcnt, char **exp, int en) {
    for (int i = 0; i < gcnt; i++) {
        int match = (got_cols[i] == en);
        for (int j = 0; match && j < en; j++) {
            if (strcmp(got[i][j], exp[j]) != 0) match = 0;
        }
        if (match) return 1;
    }
    return 0;
}

int main(void) {
    int size = 0;
    int *cols = NULL;

    /* 测试1 */
    char *s1[] = {"eat", "tea", "tan", "ate", "nat", "bat"};
    char ***r = groupAnagrams(s1, 6, &size, &cols);
    CHECK(size == 3);
    for (int i = 0; i < size; i++) qsort(r[i], (size_t)cols[i], sizeof(char*), cmp_str);
    char *g1[] = {"ate", "eat", "tea"};
    char *g2[] = {"nat", "tan"};
    char *g3[] = {"bat"};
    CHECK(contains_group(r, cols, size, g1, 3));
    CHECK(contains_group(r, cols, size, g2, 2));
    CHECK(contains_group(r, cols, size, g3, 1));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试1通过\n");

    /* 测试2 */
    char *s2[] = {""};
    r = groupAnagrams(s2, 1, &size, &cols);
    CHECK(size == 1 && cols[0] == 1 && strcmp(r[0][0], "") == 0);
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试2通过\n");

    /* 测试3 */
    char *s3[] = {"a"};
    r = groupAnagrams(s3, 1, &size, &cols);
    CHECK(size == 1 && cols[0] == 1 && strcmp(r[0][0], "a") == 0);
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
将排序后的字符串作为 key，异位词会有相同的 key。

图示：

    strs = ["eat", "tea", "tan", "ate", "nat", "bat"]

    ┌─────────────────────────────────────────┐
    │  字符串    排序后    分组                │
    │  "eat"  → "aet"  → group["aet"]        │
    │  "tea"  → "aet"  → group["aet"]        │
    │  "tan"  → "ant"  → group["ant"]        │
    │  "ate"  → "aet"  → group["aet"]        │
    │  "nat"  → "ant"  → group["ant"]        │
    │  "bat"  → "abt"  → group["abt"]        │
    └─────────────────────────────────────────┘

    结果：
    group["aet"] = ["eat", "tea", "ate"]
    group["ant"] = ["tan", "nat"]
    group["abt"] = ["bat"]

    返回: [["eat","tea","ate"], ["tan","nat"], ["bat"]]

为什么有效？
- 异位词的定义：包含相同字符，只是顺序不同
- 排序后，异位词会变成相同的字符串
- 用排序结果作为 key，可以将异位词分组

（本 C 实现用 26 字母计数签名 sig 作 key，等价于排序后字符串）

时间复杂度：O(n × k × log k)，n 是字符串数量，k 是最大字符串长度
空间复杂度：O(n × k)
*/