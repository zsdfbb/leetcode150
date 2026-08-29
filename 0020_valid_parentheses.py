"""
LeetCode 20. 有效的括号 (Valid Parentheses)

题目描述：
给定一个只包含 '(', ')', '{', '}', '[', ']' 的字符串 s，判断字符串是否有效。
有效字符串需满足：左括号必须用相同类型的右括号闭合，左括号必须以正确的顺序闭合。

示例：
输入：s = "()[]{}"
输出：true
"""


class Solution:
    def isValid(self, s: str) -> bool:
        stack = []
        mapping = {')': '(', '}': '{', ']': '['}

        for char in s:
            if char in mapping:
                if not stack or stack[-1] != mapping[char]:
                    return False
                stack.pop()
            else:
                stack.append(char)

        return len(stack) == 0


def test():
    s = Solution()
    assert s.isValid("()") == True
    print("✓ 测试1通过")
    assert s.isValid("()[]{}") == True
    print("✓ 测试2通过")
    assert s.isValid("(]") == False
    print("✓ 测试3通过")
    assert s.isValid("([)]") == False
    print("✓ 测试4通过")
    assert s.isValid("{[]}") == True
    print("✓ 测试5通过")
    print("\n所有测试通过!")


"""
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
"""

if __name__ == "__main__":
    test()
