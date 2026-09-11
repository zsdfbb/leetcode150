/*
LeetCode 3. 无重复字符的最长子串 (Longest Substring Without Repeating Characters)

题目描述：
给定一个字符串 s，请你找出其中不含有重复字符的最长子串的长度。

示例：
输入: s = "abcabcbb"
输出: 3
*/
#include <stdio.h>

int lengthOfLongestSubstring(char *s) {
    int seen[128] = {0};
    int left = 0, max_len = 0;

    for (int right = 0; s[right] != '\0'; right++) {
        while (seen[(unsigned char)s[right]]) {
            seen[(unsigned char)s[left]] = 0;
            left++;
        }
        seen[(unsigned char)s[right]] = 1;
        int len = right - left + 1;
        if (len > max_len) max_len = len;
    }
    return max_len;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(lengthOfLongestSubstring("abcabcbb") == 3);
    printf("✓ 测试1通过\n");

    CHECK(lengthOfLongestSubstring("bbbbb") == 1);
    printf("✓ 测试2通过\n");

    CHECK(lengthOfLongestSubstring("pwwkew") == 3);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
滑动窗口+哈希集合。遇到重复字符时收缩左边界。

图示：

    s = "abcabcbb"

    ┌─────────────────────────────────────────┐
    │  right=0: 'a', 窗口="a", len=1        │
    │  right=1: 'b', 窗口="ab", len=2       │
    │  right=2: 'c', 窗口="abc", len=3      │
    │  right=3: 'a' 重复! 收缩到 'a' 之后  │
    │          窗口="bca", len=3             │
    │  ...                                    │
    │  最大长度 = 3                           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(min(n, 字符集大小))
*/