"""
LeetCode 415. 字符串相加 (Add Strings)

题目描述：
给定两个以字符串形式表示的非负整数 num1 和 num2，返回 num1 和 num2 的和。
结果也以字符串形式表示。

示例：
输入：num1 = "11", num2 = "123"
输出："134"
"""


class Solution:
    def addStrings(self, num1: str, num2: str) -> str:
        result = []
        carry = 0
        i, j = len(num1) - 1, len(num2) - 1

        while i >= 0 or j >= 0 or carry:
            if i >= 0:
                carry += int(num1[i])
                i -= 1
            if j >= 0:
                carry += int(num2[j])
                j -= 1
            result.append(str(carry % 10))
            carry //= 10

        return ''.join(reversed(result))


def test():
    s = Solution()
    assert s.addStrings("11", "123") == "134"
    print("✓ 测试1通过")
    assert s.addStrings("456", "77") == "533"
    print("✓ 测试2通过")
    assert s.addStrings("0", "0") == "0"
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
从末尾开始逐位相加，类似加法竖式。

图示：

    num1 = "11", num2 = "123"

    ┌─────────────────────────────────────────┐
    │      1  1                               │
    │   + 1  2  3                             │
    │   ───────                               │
    │   1  3  4                               │
    │                                          │
    │  从右往左：                              │
    │  1+3=4, 进位0                           │
    │  1+2=3, 进位0                           │
    │  0+1=1, 进位0                           │
    │                                          │
    │  结果: "134"                            │
    └─────────────────────────────────────────┘

时间复杂度：O(max(m, n))
空间复杂度：O(max(m, n))
"""

if __name__ == "__main__":
    test()
