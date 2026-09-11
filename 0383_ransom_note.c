/*
LeetCode 383. 赎金信 (Ransom Note)

题目描述：
给你两个字符串 ransomNote 和 magazine，判断 ransomNote 能不能由 magazine 里面的字符构成。
magazine 中的每个字符只能在 ransomNote 中使用一次。

示例：
输入: ransomNote = "a", magazine = "b"
输出: false
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool canConstruct(char* ransomNote, char* magazine) {
    int count[26] = {0};
    for (int i = 0; magazine[i]; i++)
        count[magazine[i] - 'a']++;

    for (int i = 0; ransomNote[i]; i++) {
        int idx = ransomNote[i] - 'a';
        if (count[idx] <= 0) return false;
        count[idx]--;
    }
    return true;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(canConstruct("a", "b") == false);
    printf("✓ 测试1通过\n");

    CHECK(canConstruct("aa", "ab") == false);
    printf("✓ 测试2通过\n");

    CHECK(canConstruct("aa", "aab") == true);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
统计 magazine 字符频率，检查 ransomNote 字符是否足够。

图示：

    ransomNote = "aa", magazine = "aab"

    ┌─────────────────────────────────────────┐
    │  magazine 频率: {a:2, b:1}             │
    │                                          │
    │  消耗 'a': {a:1, b:1}                 │
    │  消耗 'a': {a:0, b:1}                 │
    │                                          │
    │  所有字符足够 → true                   │
    └─────────────────────────────────────────┘

时间复杂度：O(n + m)
空间复杂度：O(1)
*/