/*
LeetCode 242. 有效的字母异位词 (Valid Anagram)

题目描述：
给定两个字符串 s 和 t ，编写一个函数来判断 t 是否是 s 的字母异位词。

示例：
输入: s = "anagram", t = "nagaram"
输出: true
*/
#include <stdio.h>
#include <stdlib.h>

int isAnagram(char* s, char* t) {
    int cnt[26] = {0};

    for (int i = 0; s[i]; i++) cnt[s[i] - 'a']++;
    for (int i = 0; t[i]; i++) cnt[t[i] - 'a']--;

    for (int i = 0; i < 26; i++)
        if (cnt[i] != 0) return 0;
    return 1;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *s1 = "anagram", *t1 = "nagaram";
    CHECK(isAnagram(s1, t1) == 1);
    printf("✓ 测试1通过: \"anagram\" 和 \"nagaram\" 是异位词\n");

    CHECK(isAnagram("rat", "car") == 0);
    printf("✓ 测试2通过: \"rat\" 和 \"car\" 不是异位词\n");

    CHECK(isAnagram("a", "ab") == 0);
    printf("✓ 测试3通过: 长度不同\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
统计每个字符出现的次数。异位词的字符频率必须完全相同。

图示：

    s = "anagram", t = "nagaram"

    统计 s 的字符频率：
    ┌─────────────────────────────┐
    │  a: 3                       │
    │  n: 1                       │
    │  g: 1                       │
    │  r: 1                       │
    │  m: 1                       │
    └─────────────────────────────┘

    遍历 t，逐个减少计数：
    ┌─────────────────────────────┐
    │  n: 1-1=0 ✓                 │
    │  a: 3-1=2 ✓                 │
    │  g: 1-1=0 ✓                 │
    │  a: 2-1=1 ✓                 │
    │  r: 1-1=0 ✓                 │
    │  a: 1-1=0 ✓                 │
    │  m: 1-1=0 ✓                 │
    │                             │
    │  所有计数归零 → 是异位词    │
    └─────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)（最多26个字母）
*/