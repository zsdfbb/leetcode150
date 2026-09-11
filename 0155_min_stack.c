/*
LeetCode 155. 最小栈 (Min Stack)

题目描述：
设计一个支持 push，pop，top 操作，并能在常数时间内检索到最小元素的栈。
实现 MinStack：push, pop, top, getMin。

示例：
输入: ["MinStack","push","push","push","getMin","pop","top","getMin"]
     [[],[-2],[0],[-3],[],[],[],[]]
输出: [null,null,null,null,-3,null,0,-2]
*/
#include <stdio.h>
#include <stdlib.h>

#define CAP 10000

typedef struct {
    int stack[CAP];
    int min_stack[CAP];
    int size;
} MinStack;

MinStack* minStackCreate() {
    return calloc(1, sizeof(MinStack));
}

void minStackPush(MinStack* obj, int val) {
    obj->stack[obj->size] = val;
    if (obj->size == 0 || val <= obj->min_stack[obj->size - 1]) {
        obj->min_stack[obj->size] = val;
    } else {
        obj->min_stack[obj->size] = obj->min_stack[obj->size - 1];
    }
    obj->size++;
}

void minStackPop(MinStack* obj) {
    if (obj->size > 0) obj->size--;
}

int minStackTop(MinStack* obj) {
    return obj->stack[obj->size - 1];
}

int minStackGetMin(MinStack* obj) {
    return obj->min_stack[obj->size - 1];
}

void minStackFree(MinStack* obj) {
    free(obj);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    MinStack *ms = minStackCreate();
    minStackPush(ms, -2);
    minStackPush(ms, 0);
    minStackPush(ms, -3);
    CHECK(minStackGetMin(ms) == -3);
    printf("✓ 测试1通过: getMin == -3\n");

    minStackPop(ms);
    CHECK(minStackTop(ms) == 0);
    printf("✓ 测试2通过: top == 0\n");

    CHECK(minStackGetMin(ms) == -2);
    printf("✓ 测试3通过: getMin == -2\n");

    minStackFree(ms);
    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
辅助栈同步记录当前最小值。

图示：

    push(-2), push(0), push(-3):

    ┌─────────────────────────────────────────┐
    │  stack:    [-2, 0, -3]                 │
    │  min_stack: [-2, -3]                   │
    │                                          │
    │  getMin() = -3 (min_stack栈顶)        │
    │  pop() → 弹出-3                        │
    │  stack:    [-2, 0]                     │
    │  min_stack: [-2]                        │
    │  top() = 0                              │
    │  getMin() = -2                          │
    └─────────────────────────────────────────┘

时间复杂度：所有操作 O(1)
空间复杂度：O(n)
*/