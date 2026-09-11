/*
LeetCode 739. 每日温度 (Daily Temperatures)

题目描述：
给定一个整数数组 temperatures，表示每天的温度，返回一个数组 answer，
其中 answer[i] 是指对于第 i 天，下一个更高温度出现在几天后。
如果气温在这之后都不会升高，请在该位置用 0 来代替。

示例：
输入：temperatures = [73,74,75,71,69,72,76,73]
输出：[1,1,4,2,1,1,0,0]
*/
#include <stdio.h>
#include <stdlib.h>

int* dailyTemperatures(int *temperatures, int temperaturesSize, int *returnSize) {
    int n = temperaturesSize;
    int *answer = malloc((size_t)(n > 0 ? n : 1) * sizeof(int));
    int *stack = malloc((size_t)(n > 0 ? n : 1) * sizeof(int));
    int top = 0;

    for (int i = 0; i < n; i++) {
        while (top > 0 && temperatures[stack[top - 1]] < temperatures[i]) {
            int j = stack[--top];
            answer[j] = i - j;
        }
        stack[top++] = i;
    }
    /* 栈中剩余的天数没有更高温度，保持 0 */
    while (top > 0) answer[stack[--top]] = 0;

    free(stack);
    *returnSize = n;
    return answer;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int size, *r;
    int ok;

    int t1[] = {73, 74, 75, 71, 69, 72, 76, 73};
    r = dailyTemperatures(t1, 8, &size);
    ok = (size == 8);
    int e1[] = {1, 1, 4, 2, 1, 1, 0, 0};
    for (int i = 0; i < 8 && ok; i++) if (r[i] != e1[i]) ok = 0;
    CHECK(ok);
    free(r);
    printf("✓ 测试1通过\n");

    int t2[] = {30, 40, 50, 60};
    r = dailyTemperatures(t2, 4, &size);
    ok = (size == 4);
    int e2[] = {1, 1, 1, 0};
    for (int i = 0; i < 4 && ok; i++) if (r[i] != e2[i]) ok = 0;
    CHECK(ok);
    free(r);
    printf("✓ 测试2通过\n");

    int t3[] = {30, 60, 90};
    r = dailyTemperatures(t3, 3, &size);
    ok = (size == 3);
    int e3[] = {1, 1, 0};
    for (int i = 0; i < 3 && ok; i++) if (r[i] != e3[i]) ok = 0;
    CHECK(ok);
    free(r);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
单调栈。维护一个递减的栈，记录未找到更高温度的天数索引。

图示：

    temperatures = [73, 74, 75, 71, 69, 72, 76, 73]

    ┌─────────────────────────────────────────┐
    │  i=0, temp=73: 栈空，压入              │
    │  栈: [0]                               │
    │                                          │
    │  i=1, temp=74: 73<74, 弹出0            │
    │  answer[0] = 1-0 = 1                   │
    │  栈: [1]                               │
    │                                          │
    │  i=2, temp=75: 74<75, 弹出1            │
    │  answer[1] = 2-1 = 1                   │
    │  栈: [2]                               │
    │                                          │
    │  i=3, temp=71: 75>71, 压入             │
    │  栈: [2, 3]                            │
    │                                          │
    │  i=4, temp=69: 71>69, 压入             │
    │  栈: [2, 3, 4]                         │
    │                                          │
    │  i=5, temp=72: 弹出4,3                  │
    │  answer[4] = 5-4 = 1                   │
    │  answer[3] = 5-3 = 2                   │
    │  75>72, 压入5                          │
    │  栈: [2, 5]                            │
    │                                          │
    │  i=6, temp=76: 弹出5,2                  │
    │  answer[5] = 6-5 = 1                   │
    │  answer[2] = 6-2 = 4                   │
    │  栈: [6]                               │
    │                                          │
    │  i=7, temp=73: 76>73, 压入             │
    │  栈: [6, 7]                            │
    │                                          │
    │  结果: [1,1,4,2,1,1,0,0]               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/