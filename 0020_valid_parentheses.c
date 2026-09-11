/*
LeetCode 20. 有效的括号 (Valid Parentheses)

题目描述：
给定一个只包含 '(', ')', '{', '}', '[', ']' 的字符串 s，判断字符串是否有效。
有效字符串需满足：左括号必须用相同类型的右括号闭合，左括号必须以正确的顺序闭合。

示例：
输入: s = "()[]{}"
输出: true
*/
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

bool isValid(char *s) {
    char stack[10000];
    int top = 0;
    int n = (int)strlen(s);

    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (c == '(' || c == '{' || c == '[') {
            stack[top++] = c;
        } else {
            if (top == 0) return false;
            char m = stack[--top];
            if (!((c == ')' && m == '(') ||
                  (c == '}' && m == '{') ||
                  (c == ']' && m == '['))) {
                return false;
            }
        }
    }
    return top == 0;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(isValid("()") == true);
    printf("✓ 测试1通过\n");

    CHECK(isValid("()[]{}") == true);
    printf("✓ 测试2通过\n");

    CHECK(isValid("(]") == false);
    printf("✓ 测试3通过\n");

    CHECK(isValid("([)]") == false);
    printf("✓ 测试4通过\n");

    CHECK(isValid("{[]}") == true);
    printf("✓ 测试5通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
栈。遇到左括号入栈，遇到右括号检查栈顶是否匹配。

图示：

    s = "{[()]}"

    ┌─────────────────────────────────────────┐
    │  '{' → 入栈: ['{']                    │
    │  '[' → 入栈: ['{', '[']               │
    │  '(' → 入栈: ['{', '[', '(']         │
    │  ')' → 栈顶 '(' 匹配, 出栈           │
    │          栈: ['{', '[']               │
    │  ']' → 栈顶 '[' 匹配, 出栈           │
    │          栈: ['{']                    │
    │  '}' → 栈顶 '{' 匹配, 出栈           │
    │          栈: []                        │
    │                                          │
    │  栈空 → 有效                           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/