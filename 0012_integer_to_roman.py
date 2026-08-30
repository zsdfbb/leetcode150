"""
LeetCode 12. 整数转罗马数字 (Integer to Roman)

题目描述：
七个不同的符号代表罗马数字，其值如下：

符号          值
I             1
V             5
X             10
L             50
C             100
D             500
M             1000

罗马数字是通过从大到小拼接符号得到的，从最高位开始。1000=M, 900=CM, 90=XC。
规则：
1. 重复几次：I, X, C, M 可以重复三次代表 3 次相加。
2. 加法规则：高位 + 低位（如 VI = 5 + 1 = 6）。
3. 减法规则：I, X, C 放在 V, X, L, C, D, M 之前时做减法（IV=4, IX=9, XL=40, XC=90, CD=400, CM=900）。
给定一个整数，将其转换为罗马数字。

示例：
输入：num = 3
输出："III"

输入：num = 4
输出："IV"

输入：num = 1994
输出："MCMXCIV"
"""

class Solution:
    def intToRoman(self, num: int) -> str:
        pairs = [
            (1000, 'M'), (900, 'CM'), (500, 'D'), (400, 'CD'),
            (100, 'C'), (90, 'XC'), (50, 'L'), (40, 'XL'),
            (10, 'X'), (9, 'IX'), (5, 'V'), (4, 'IV'),
            (1, 'I'),
        ]
        res = []
        for value, symbol in pairs:
            while num >= value:
                res.append(symbol)
                num -= value
        return ''.join(res)


def test():
    s = Solution()
    assert s.intToRoman(3) == "III"
    print("✓ 测试1通过: 3 -> III")
    assert s.intToRoman(4) == "IV"
    print("✓ 测试2通过: 4 -> IV")
    assert s.intToRoman(9) == "IX"
    print("✓ 测试3通过: 9 -> IX")
    assert s.intToRoman(58) == "LVIII"
    print("✓ 测试4通过: 58 -> LVIII")
    assert s.intToRoman(1994) == "MCMXCIV"
    print("✓ 测试5通过: 1994 -> MCMXCIV")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
贪心 + 硬编码对照表。把所有可能的"值-符号"对按从大到小排好，
对每个符号尽量多地使用，直到剩余数字小于该符号的值，再换更小的。

图示：

    num = 1994

    ┌─────────────────────────────────────────┐
    │  步骤  value  symbol  剩余 num          │
    │   1    1000   M      994              │
    │   2    900    CM     94               │
    │   3    90     XC     4                │
    │   4    4      IV     0                │
    │                                         │
    │  拼接结果："M" + "CM" + "XC" + "IV"   │
    │         = "MCMXCIV"                    │
    └─────────────────────────────────────────┘

    关键：对照表里必须包含 900/400/90/40/9/4 这 6 个减法形式，
    才能用贪心直接拼出所有合法罗马数字。

时间复杂度：O(1)（数字最多 15 个字符级别）
空间复杂度：O(1)（res 长度固定，最多约 15 个符号）。
"""

if __name__ == "__main__":
    test()
