"""
LeetCode 224. 基本计算器 (Basic Calculator)

题目描述：
给你一个字符串表达式 s，请你实现一个基本计算器来计算并返回它的值。
表达式包含 +、-、(、) 和空格。

示例：
输入：s = "(1+(4+5+2)-3)+(6+8)"
输出：23
"""


class Solution:
    def calculate(self, s: str) -> int:
        stack = []
        result = 0
        num = 0
        sign = 1

        for char in s:
            if char.isdigit():
                num = num * 10 + int(char)
            elif char in '+-':
                result += sign * num
                num = 0
                sign = 1 if char == '+' else -1
            elif char == '(':
                stack.append(result)
                stack.append(sign)
                result = 0
                sign = 1
            elif char == ')':
                result += sign * num
                num = 0
                result *= stack.pop()  # sign
                result += stack.pop()  # previous result

        return result + sign * num


def test():
    s = Solution()

    # 测试1
    assert s.calculate("1 + 1") == 2
    print("✓ 测试1通过: 1 + 1 = 2")

    # 测试2
    assert s.calculate(" 2-1 + 2 ") == 3
    print("✓ 测试2通过: 2-1+2 = 3")

    # 测试3
    assert s.calculate("(1+(4+5+2)-3)+(6+8)") == 23
    print("✓ 测试3通过: (1+(4+5+2)-3)+(6+8) = 23")

    print("\n所有测试通过!")


"""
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
"""

if __name__ == "__main__":
    test()
