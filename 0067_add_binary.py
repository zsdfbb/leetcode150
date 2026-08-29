"""
LeetCode 67. 二进制求和 (Add Binary)

题目描述：
给你两个二进制字符串 a 和 b，以二进制字符串的形式返回它们的和。

示例：
输入：a = "11", b = "1"
输出："100"
"""


class Solution:
    def addBinary(self, a: str, b: str) -> str:
        result = []
        carry = 0
        i, j = len(a) - 1, len(b) - 1

        while i >= 0 or j >= 0 or carry:
            if i >= 0:
                carry += int(a[i])
                i -= 1
            if j >= 0:
                carry += int(b[j])
                j -= 1
            result.append(str(carry % 2))
            carry //= 2

        return ''.join(reversed(result))


def test():
    s = Solution()
    assert s.addBinary("11", "1") == "100"
    print("✓ 测试1通过: 11 + 1 = 100")
    assert s.addBinary("1010", "1011") == "10101"
    print("✓ 测试2通过: 1010 + 1011 = 10101")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
从末尾开始逐位相加，处理进位。

图示：

    a = "11", b = "1"

    ┌─────────────────────────────────────────┐
    │  位置:  1  0                            │
    │  a:     1  1                            │
    │  b:        1                            │
    │                                          │
    │  位置0: 1+1+0(进位) = 2                 │
    │         写0，进位1                      │
    │                                          │
    │  位置1: 1+0+1(进位) = 2                 │
    │         写0，进位1                      │
    │                                          │
    │  进位1: 写1                             │
    │                                          │
    │  结果: "100"                            │
    └─────────────────────────────────────────┘

时间复杂度：O(max(m, n))
空间复杂度：O(max(m, n))
"""

if __name__ == "__main__":
    test()
