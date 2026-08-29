"""
LeetCode 125. 验证回文串 (Valid Palindrome)

题目描述：
如果在将所有大写字符转换为小写字符并移除所有非字母数字字符之后，
短语正着读和反着读都一样，则可以认为该短语是一个回文串。

示例：
输入：s = "A man, a plan, a canal: Panama"
输出：true
"""


class Solution:
    def isPalindrome(self, s: str) -> bool:
        filtered = ''.join(c.lower() for c in s if c.isalnum())
        return filtered == filtered[::-1]


def test():
    s = Solution()
    assert s.isPalindrome("A man, a plan, a canal: Panama") == True
    print("✓ 测试1通过")
    assert s.isPalindrome("race a car") == False
    print("✓ 测试2通过")
    assert s.isPalindrome(" ") == True
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
过滤非字母数字字符，转小写，判断是否回文。

图示：

    s = "A man, a plan, a canal: Panama"

    ┌─────────────────────────────────────────┐
    │  过滤后: "amanaplanacanalpanama"       │
    │  反转后: "amanaplanacanalpanama"       │
    │  相等 → 是回文                         │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
