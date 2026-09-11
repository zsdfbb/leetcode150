/*
LeetCode 22. 括号生成 (Generate Parentheses)

题目描述：
数字 n 代表生成括号的对数，请你设计一个函数，用于能够生成所有可能的并且有效的括号组合。

示例：
输入：n = 3
输出：["((()))","(()())","(())()","()(())","()()()"]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void backtrack(char *path, int pos, int open, int close, int n,
                      char **result, int *count) {
    if (pos == 2 * n) {
        char *s = malloc((size_t)pos + 1);
        memcpy(s, path, (size_t)pos);
        s[pos] = '\0';
        result[*count] = s;
        (*count)++;
        return;
    }

    if (open < n) {
        path[pos] = '(';
        backtrack(path, pos + 1, open + 1, close, n, result, count);
    }
    if (close < open) {
        path[pos] = ')';
        backtrack(path, pos + 1, open, close + 1, n, result, count);
    }
}

char** generateParenthesis(int n, int* returnSize) {
    int cap = 5000;
    char **result = malloc(sizeof(char*) * (size_t)cap);
    int count = 0;
    char *path = malloc((size_t)(2 * n) + 1);
    backtrack(path, 0, 0, 0, n, result, &count);
    free(path);
    *returnSize = count;
    return result;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int contains(char **arr, int n, const char *s) {
    for (int i = 0; i < n; i++)
        if (strcmp(arr[i], s) == 0) return 1;
    return 0;
}

int main(void) {
    int size;

    char **r = generateParenthesis(3, &size);
    CHECK(size == 5 && contains(r, size, "((()))"));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    printf("✓ 测试1通过: n=3 生成5种\n");

    r = generateParenthesis(1, &size);
    CHECK(size == 1 && strcmp(r[0], "()") == 0);
    free(r[0]);
    free(r);
    printf("✓ 测试2通过: n=1\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
回溯法。维护左右括号数量，只有合法时才添加。

图示：

    n = 3

    ┌─────────────────────────────────────────┐
    │  回溯树：                               │
    │                                          │
    │                 ()                      │
    │                /  \                     │
    │             (())  ()()                  │
    │            /   \    \                   │
    │       ((())) (()()) ()()()              │
    │                                          │
    │  合法条件：                              │
    │  - 左括号数 < n 时可以加 '('            │
    │  - 右括号数 < 左括号数时可以加 ')'      │
    └─────────────────────────────────────────┘

    以 "(()" 为例：
    ┌─────────────────────────────────────────┐
    │  open=2, close=1                        │
    │  可以加 '(': open < 3                   │
    │  可以加 ')': close < open               │
    │                                          │
    │  加 '(' → "((("                         │
    │  加 ')' → "(())"                        │
    └─────────────────────────────────────────┘

时间复杂度：O(4^n / √n)（卡特兰数）
空间复杂度：O(n)
*/
