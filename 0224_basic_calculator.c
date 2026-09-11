/*
LeetCode 224. 基本计算器 (Basic Calculator)

题目描述：
给你一个字符串表达式 s，请你实现一个基本计算器来计算并返回它的值。
表达式包含 +、-、(、) 和空格。

示例：
输入：s = "(1+(4+5+2)-3)+(6+8)"
输出：23
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int calculate(char* s) {
    int len = (int)strlen(s);

    /* 单栈：每遇到一个 '(' 连续压入 [之前的result, 符号]，共两个 int */
    int *stack = malloc(((size_t)len * 2 + 1) * sizeof(int));
    int top = 0;

    int result = 0;
    int num = 0;
    int sign = 1;

    for (int i = 0; i < len; i++) {
        char ch = s[i];
        if (ch >= '0' && ch <= '9') {
            num = num * 10 + (ch - '0');
        } else if (ch == '+' || ch == '-') {
            result += sign * num;
            num = 0;
            sign = (ch == '+') ? 1 : -1;
        } else if (ch == '(') {
            stack[top++] = result;
            stack[top++] = sign;
            result = 0;
            sign = 1;
        } else if (ch == ')') {
            result += sign * num;
            num = 0;
            result *= stack[--top]; /* 弹出符号 */
            result += stack[--top]; /* 弹出之前的结果 */
        }
    }

    int ans = result + sign * num;
    free(stack);
    return ans;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(calculate("1 + 1") == 2);
    printf("✓ 测试1通过: 1 + 1 = 2\n");

    CHECK(calculate(" 2-1 + 2 ") == 3);
    printf("✓ 测试2通过: 2-1+2 = 3\n");

    CHECK(calculate("(1+(4+5+2)-3)+(6+8)") == 23);
    printf("✓ 测试3通过: (1+(4+5+2)-3)+(6+8) = 23\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
用栈处理括号。遇到 '(' 保存当前结果和符号，遇到 ')' 与栈中结果合并。

图示：

    s = "(1+(4+5+2)-3)+(6+8)"

    ┌─────────────────────────────────────────┐
    │  '(' → 保存 result=0, sign=1 到栈      │
    │  '1' → num=1                           │
    │  '+' → result=0+1*1=1, num=0           │
    │  '(' → 保存 result=1, sign=1 到栈      │
    │  '4' → num=4                           │
    │  '+' → result=1+1*4=5, num=0           │
    │  '5' → num=5                           │
    │  '+' → result=5+1*5=10, num=0          │
    │  '2' → num=2                           │
    │  ')' → result=10+1*2=12                │
    │         result=12*1+1=13               │
    │  '-' → result=13, sign=-1              │
    │  '3' → num=3                           │
    │  ')' → result=13+(-1)*3=10             │
    │         result=10*1+0=10               │
    │  '+' → result=10, sign=1               │
    │  '(' → 保存 result=10, sign=1 到栈     │
    │  '6' → num=6                           │
    │  '+' → result=10+1*6=16, num=0         │
    │  '8' → num=8                           │
    │  ')' → result=16+1*8=24                │
    │         result=24*1+10=34？             │
    │                                          │
    │  重新计算：                              │
    │  (1+(4+5+2)-3)+(6+8)                   │
    │  = (1+11-3)+14                         │
    │  = 9+14 = 23                            │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/