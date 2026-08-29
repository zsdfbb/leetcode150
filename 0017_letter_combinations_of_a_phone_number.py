"""
LeetCode 17. 电话号码的字母组合 (Letter Combinations of a Phone Number)

题目描述：
给定一个仅包含数字 2-9 的字符串，返回所有它能表示的字母组合。

示例：
输入：digits = "23"
输出：["ad","ae","af","bd","be","bf","cd","ce","cf"]
"""

from typing import List


class Solution:
    def letterCombinations(self, digits: str) -> List[str]:
        if not digits:
            return []

        phone = {
            '2': 'abc', '3': 'def', '4': 'ghi', '5': 'jkl',
            '6': 'mno', '7': 'pqrs', '8': 'tuv', '9': 'wxyz'
        }

        result = []

        def backtrack(index, path):
            if index == len(digits):
                result.append(path)
                return
            for char in phone[digits[index]]:
                backtrack(index + 1, path + char)

        backtrack(0, "")
        return result


def test():
    s = Solution()
    result = s.letterCombinations("23")
    assert sorted(result) == ["ad","ae","af","bd","be","bf","cd","ce","cf"]
    print("✓ 测试1通过")
    assert s.letterCombinations("") == []
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

回溯法，对每个数字对应的字母进行组合。
"""

if __name__ == "__main__":
    test()
