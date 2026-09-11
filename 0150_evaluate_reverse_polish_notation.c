/*
LeetCode 150. 逆波兰表达式求值 (Evaluate Reverse Polish Notation)

题目描述：
给你一个字符串数组 tokens，表示一个逆波兰表达式。
逆波兰表达式：后缀表达式，运算符放在操作数后面。

示例：
输入：tokens = ["2","1","+","3","*"]
输出：9
解释：((2 + 1) * 3) = 9
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int evalRPN(char** tokens, int tokensSize) {
    int stack[10000]; /* C 用 int 数组做栈 */
    int top = 0;

    for (int i = 0; i < tokensSize; i++) {
        int c = tokens[i][0];
        int is_op = (c == '+' || c == '-' || c == '*' || c == '/') && tokens[i][1] == '\0';
        if (is_op) {
            int b = stack[--top];
            int a = stack[--top];
            if (c == '+') stack[top++] = a + b;
            else if (c == '-') stack[top++] = a - b;
            else if (c == '*') stack[top++] = a * b;
            else stack[top++] = a / b; /* C 整数除法向零截断, 与 LeetCode 要求一致 */
        } else {
            stack[top++] = atoi(tokens[i]);
        }
    }
    return stack[0];
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *t1[] = {"2", "1", "+", "3", "*"};
    CHECK(evalRPN(t1, 5) == 9);
    printf("✓ 测试1通过: (2+1)*3=9\n");

    char *t2[] = {"4", "13", "5", "/", "+"};
    CHECK(evalRPN(t2, 5) == 6);
    printf("✓ 测试2通过: 4+(13/5)=6\n");

    char *t3[] = {"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"};
    CHECK(evalRPN(t3, 13) == 22);
    printf("✓ 测试3通过: 长表达式=22\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
用栈。遇到数字入栈，遇到运算符弹出两个数计算后入栈。

图示：

    tokens = ["2", "1", "+", "3", "*"]

    ┌─────────────────────────────────────────┐
    │  "2" → 入栈: [2]                       │
    │  "1" → 入栈: [2, 1]                    │
    │  "+" → 弹出 1,2, 计算 2+1=3, 入栈     │
    │         stack: [3]                       │
    │  "3" → 入栈: [3, 3]                    │
    │  "*" → 弹出 3,3, 计算 3*3=9, 入栈     │
    │         stack: [9]                       │
    │                                          │
    │  结果: 9                                 │
    └─────────────────────────────────────────┘

注意除法：
- Python 的 // 是向下取整
- 题目要求向零取整，用 int(a/b)
- C 的整数除法 a/b 本身就是向零截断，与 LeetCode 要求一致

时间复杂度：O(n)
空间复杂度：O(n)
*/