"""
LeetCode 155. 最小栈 (Min Stack)

题目描述：
设计一个支持 push，pop，top 操作，并能在常数时间内检索到最小元素的栈。
实现 MinStack 类：push, pop, top, getMin。

示例：
输入：["MinStack","push","push","push","getMin","pop","top","getMin"]
     [[],[-2],[0],[-3],[],[],[],[]]
输出：[null,null,null,null,-3,null,0,-2]
"""


class MinStack:
    def __init__(self):
        self.stack = []
        self.min_stack = []

    def push(self, val: int) -> None:
        self.stack.append(val)
        if not self.min_stack or val <= self.min_stack[-1]:
            self.min_stack.append(val)

    def pop(self) -> None:
        val = self.stack.pop()
        if val == self.min_stack[-1]:
            self.min_stack.pop()

    def top(self) -> int:
        return self.stack[-1]

    def getMin(self) -> int:
        return self.min_stack[-1]


def test():
    ms = MinStack()
    ms.push(-2)
    ms.push(0)
    ms.push(-3)
    assert ms.getMin() == -3
    ms.pop()
    assert ms.top() == 0
    assert ms.getMin() == -2
    print("✓ 测试通过")


"""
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
"""

if __name__ == "__main__":
    test()
