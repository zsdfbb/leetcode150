/*
LeetCode 17. 电话号码的字母组合 (Letter Combinations of a Phone Number)

题目描述：
给定一个仅包含数字 2-9 的字符串，返回所有它能表示的字母组合。

示例：
输入: digits = "23"
输出: ["ad","ae","af","bd","be","bf","cd","ce","cf"]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char** letterCombinations(char *digits, int *returnSize) {
    const char *mapping[10] = {"",    "",    "abc", "def", "ghi",
                               "jkl", "mno", "pqrs", "tuv", "wxyz"};

    int n = (int)strlen(digits);
    if (n == 0) {
        *returnSize = 0;
        return NULL;
    }

    int total = 1;
    for (int i = 0; i < n; i++) {
        total *= (int)strlen(mapping[digits[i] - '0']);
    }

    char **res = malloc((size_t)total * sizeof(char*));
    for (int i = 0; i < total; i++) {
        res[i] = malloc((size_t)n + 1);
    }

    /* 用组合序号枚举：低位对应最后一个数字的选择 */
    for (int idx = 0; idx < total; idx++) {
        int t = idx;
        for (int pos = n - 1; pos >= 0; pos--) {
            const char *letters = mapping[digits[pos] - '0'];
            int m = (int)strlen(letters);
            res[idx][pos] = letters[t % m];
            t /= m;
        }
        res[idx][n] = '\0';
    }

    *returnSize = total;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int size;

    char **r = letterCombinations("23", &size);
    CHECK(size == 9);
    const char *expected[] = {"ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"};
    for (int i = 0; i < size; i++) {
        CHECK(strcmp(r[i], expected[i]) == 0);
        free(r[i]);
    }
    free(r);
    printf("✓ 测试1通过\n");

    r = letterCombinations("", &size);
    CHECK(size == 0 && r == NULL);
    free(r);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

回溯法，对每个数字对应的字母进行组合。
每步递归选择当前数字的一个字母，拼接到路径上，走到末尾时收集一条完整组合。

时间复杂度：O(4^n * n)，n 为数字个数（每个数字最多对应 4 个字母）。
空间复杂度：O(n)（递归深度 + 结果存储）。
*/