/*
LeetCode 232. 用栈实现队列 (Implement Queue using Stacks)

题目描述：
请你仅使用两个栈实现先入先出队列。队列应当支持一般队列支持的所有操作。
实现 MyQueue 类：push, pop, peek, empty。

示例：
输入: ["MyQueue", "push", "push", "peek", "pop", "empty"]
     [[], [1], [2], [], [], []]
输出: [null, null, null, 1, 1, false]
*/
#include <stdio.h>
#include <stdlib.h>

#define CAP 10000

typedef struct {
    int stack_in[CAP];
    int in_top;
    int stack_out[CAP];
    int out_top;
} MyQueue;

MyQueue* myQueueCreate() {
    MyQueue *q = calloc(1, sizeof(MyQueue));
    return q;
}

void myQueuePush(MyQueue* obj, int x) {
    obj->stack_in[obj->in_top++] = x;
}

static void transfer(MyQueue *obj) {
    if (obj->out_top == 0) {
        while (obj->in_top > 0) {
            obj->stack_out[obj->out_top++] = obj->stack_in[--obj->in_top];
        }
    }
}

int myQueuePop(MyQueue* obj) {
    transfer(obj);
    return obj->stack_out[--obj->out_top];
}

int myQueuePeek(MyQueue* obj) {
    transfer(obj);
    return obj->stack_out[obj->out_top - 1];
}

int myQueueEmpty(MyQueue* obj) {
    return obj->in_top == 0 && obj->out_top == 0;
}

void myQueueFree(MyQueue* obj) {
    free(obj);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    MyQueue *q = myQueueCreate();
    myQueuePush(q, 1);
    myQueuePush(q, 2);
    CHECK(myQueuePeek(q) == 1);
    printf("✓ 测试1通过: peek == 1\n");

    CHECK(myQueuePop(q) == 1);
    printf("✓ 测试2通过: pop == 1\n");

    CHECK(myQueueEmpty(q) == 0);
    printf("✓ 测试3通过: empty == false\n");

    CHECK(myQueuePop(q) == 2);
    CHECK(myQueueEmpty(q) == 1);
    printf("✓ 测试4通过: 全部弹出后 empty == true\n");

    myQueueFree(q);
    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
两个栈。输入栈负责接收，输出栈负责弹出。输出栈为空时将输入栈全部倒入。

图示：

    push(1), push(2):

    ┌─────────────────────────────────────────┐
    │  stack_in: [1, 2]                      │
    │  stack_out: []                         │
    │                                          │
    │  peek(): 倒入stack_out                 │
    │  stack_in: []                          │
    │  stack_out: [2, 1]                     │
    │  peek = 1 (栈顶)                       │
    │                                          │
    │  pop(): 弹出1                          │
    │  stack_out: [2]                        │
    └─────────────────────────────────────────┘

时间复杂度：push O(1), pop/peek 均摊 O(1)
空间复杂度：O(n)
*/