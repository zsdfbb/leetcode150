"""
LeetCode 22. 括号生成 (Generate Parentheses)

题目描述：
数字 n 代表生成括号的对数，请你设计一个函数，用于能够生成所有可能的并且有效的括号组合。

示例：
输入：n = 3
输出：["((()))","(()())","(())()","()(())","()()()"]
"""

from typing import List


class Solution:
    def generateParenthesis(self, n: int) -> List[str]:
        result = []

        def backtrack(path: str, open_count: int, close_count: int) -> None:
            if len(path) == 2 * n:
                result.append(path)
                return

            if open_count < n:
                backtrack(path + '(', open_count + 1, close_count)
            if close_count < open_count:
                backtrack(path + ')', open_count, close_count + 1)

        backtrack('', 0, 0)
        return result


def test():
    s = Solution()

    # 测试1
    result = s.generateParenthesis(3)
    assert len(result) == 5
    assert "((()))" in result
    print("✓ 测试1通过: n=3 生成5种")

    # 测试2
    result = s.generateParenthesis(1)
    assert result == ["()"]
    print("✓ 测试2通过: n=1")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
回溯法。维护左右括号数量，只有合法时才添加。

图示：

    n = 3

    ┌─────────────────────────────────────────┐
    │  回溯树：                               │
    │                                          │
    │                 ()                      │
    │                /  \                     │
    │             (())  ()()                  │
    │            /   \    \                   │
    │       ((())) (()()) ()()()              │
    │                                          │
    │  合法条件：                              │
    │  - 左括号数 < n 时可以加 '('            │
    │  - 右括号数 < 左括号数时可以加 ')'      │
    └─────────────────────────────────────────┘

    以 "(()" 为例：
    ┌─────────────────────────────────────────┐
    │  open=2, close=1                        │
    │  可以加 '(': open < 3                   │
    │  可以加 ')': close < open               │
    │                                          │
    │  加 '(' → "((("                         │
    │  加 ')' → "(())"                        │
    └─────────────────────────────────────────┘

时间复杂度：O(4^n / √n)（卡特兰数）
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
