"""
LeetCode 150. 逆波兰表达式求值 (Evaluate Reverse Polish Notation)

题目描述：
给你一个字符串数组 tokens，表示一个逆波兰表达式。
逆波兰表达式：后缀表达式，运算符放在操作数后面。

示例：
输入：tokens = ["2","1","+","3","*"]
输出：9
解释：((2 + 1) * 3) = 9
"""

from typing import List


class Solution:
    def evalRPN(self, tokens: List[str]) -> int:
        stack = []
        ops = {'+', '-', '*', '/'}

        for token in tokens:
            if token in ops:
                b, a = stack.pop(), stack.pop()
                if token == '+':
                    stack.append(a + b)
                elif token == '-':
                    stack.append(a - b)
                elif token == '*':
                    stack.append(a * b)
                elif token == '/':
                    stack.append(int(a / b))
            else:
                stack.append(int(token))

        return stack[0]


def test():
    s = Solution()

    # 测试1
    assert s.evalRPN(["2","1","+","3","*"]) == 9
    print("✓ 测试1通过: (2+1)*3=9")

    # 测试2
    assert s.evalRPN(["4","13","5","/","+"]) == 6
    print("✓ 测试2通过: 4+(13/5)=6")

    # 测试3
    assert s.evalRPN(["10","6","9","3","+","-11","*","/","*","17","+","5","+"]) == 22
    print("✓ 测试3通过")

    print("\n所有测试通过!")


"""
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

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
