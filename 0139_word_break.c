/*
LeetCode 139. 单词拆分 (Word Break)

题目描述：
给你一个字符串 s 和一个字符串列表 wordDict 作为字典。
如果可以利用字典中出现的一个或多个单词拼接出 s 则返回 true。

示例：
输入：s = "leetcode", wordDict = ["leet","code"]
输出：true
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int wordBreak(char* s, char** wordDict, int wordDictSize) {
    int len = (int)strlen(s);
    /* dp[i] 表示 s[0:i] 是否可拆分 */
    int *dp = calloc((size_t)len + 1, sizeof(int));
    dp[0] = 1;

    for (int i = 1; i <= len; i++) {
        for (int j = 0; j < i; j++) {
            if (!dp[j]) continue;
            for (int k = 0; k < wordDictSize; k++) {
                int wl = (int)strlen(wordDict[k]);
                if (i - j == wl && strncmp(s + j, wordDict[k], (size_t)wl) == 0) {
                    dp[i] = 1;
                    break;
                }
            }
            if (dp[i]) break;
        }
    }

    int res = dp[len];
    free(dp);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *d1[] = {"leet", "code"};
    CHECK(wordBreak("leetcode", d1, 2) == 1);
    printf("✓ 测试1通过\n");

    char *d2[] = {"apple", "pen"};
    CHECK(wordBreak("applepenapple", d2, 2) == 1);
    printf("✓ 测试2通过\n");

    char *d3[] = {"cats", "dog", "sand", "and", "cat"};
    CHECK(wordBreak("catsandog", d3, 5) == 0);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
动态规划。dp[i] 表示 s[0:i] 是否可以被拆分。

图示：

    s = "leetcode", wordDict = ["leet", "code"]

    ┌─────────────────────────────────────────┐
    │  dp[0] = True (空字符串)               │
    │                                          │
    │  dp[4] = True (s[0:4]="leet" 在字典)  │
    │  dp[8] = True (dp[4]=True 且           │
    │          s[4:8]="code" 在字典)         │
    │                                          │
    │  结果: dp[8] = True                     │
    └─────────────────────────────────────────┘

时间复杂度：O(n² × m)，n是s长度，m是平均单词长度
空间复杂度：O(n)
*/