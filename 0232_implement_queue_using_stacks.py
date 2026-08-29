"""
LeetCode 232. 用栈实现队列 (Implement Queue using Stacks)

题目描述：
请你仅使用两个栈实现先入先出队列。队列应当支持一般队列支持的所有操作。
实现 MyQueue 类：push, pop, peek, empty。

示例：
输入：["MyQueue", "push", "push", "peek", "pop", "empty"]
     [[], [1], [2], [], [], []]
输出：[null, null, null, 1, 1, false]
"""


class MyQueue:
    def __init__(self):
        self.stack_in = []
        self.stack_out = []

    def push(self, x: int) -> None:
        self.stack_in.append(x)

    def _transfer(self):
        if not self.stack_out:
            while self.stack_in:
                self.stack_out.append(self.stack_in.pop())

    def pop(self) -> int:
        self._transfer()
        return self.stack_out.pop()

    def peek(self) -> int:
        self._transfer()
        return self.stack_out[-1]

    def empty(self) -> bool:
        return not self.stack_in and not self.stack_out


def test():
    q = MyQueue()
    q.push(1)
    q.push(2)
    assert q.peek() == 1
    assert q.pop() == 1
    assert q.empty() == False
    print("✓ 测试通过")


"""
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
"""

if __name__ == "__main__":
    test()
