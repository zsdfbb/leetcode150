"""
LeetCode 6. Z 字形变换 (Zigzag Conversion)

题目描述：
将一个给定字符串 s 根据给定的行数 numRows ，以从上往下、从左到右进行 Z 字形排列。
比如输入字符串为 "PAYPALISHIRING" 行数为 3 时，排列如下：
P   A   H   N
A P L S I I G
Y   I   R
之后，你的输出需要从左往右逐行读取，产生一个新字符串："PAHNAPLSIIGYIR"。

示例：
输入：s = "PAYPALISHIRING", numRows = 3
输出："PAHNAPLSIIGYIR"

输入：s = "PAYPALISHIRING", numRows = 4
输出："PINALSIGYAHRPI"
解释：
P     I    N
A   L S  I G
Y A   H R
P     I
"""

class Solution:
    def convert(self, s: str, numRows: int) -> str:
        if numRows == 1 or numRows >= len(s):
            return s

        rows = [''] * numRows
        cur, step = 0, -1

        for ch in s:
            rows[cur] += ch
            if cur == 0 or cur == numRows - 1:
                step = -step
            cur += step

        return ''.join(rows)


def test():
    s = Solution()
    assert s.convert("PAYPALISHIRING", 3) == "PAHNAPLSIIGYIR"
    print("✓ 测试1通过: PAYPALISHIRING/3 -> PAHNAPLSIIGYIR")
    assert s.convert("PAYPALISHIRING", 4) == "PINALSIGYAHRPI"
    print("✓ 测试2通过: PAYPALISHIRING/4 -> PINALSIGYAHRPI")
    assert s.convert("A", 1) == "A"
    print("✓ 测试3通过: numRows=1 边界")
    assert s.convert("AB", 1) == "AB"
    print("✓ 测试4通过: numRows=1 边界")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
按行模拟。维护一个当前行号 cur 与方向 step（向下 +1 / 向上 -1）。
到达第一行或最后一行时翻转方向。

图示：

    s = "PAYPALISHIRING", numRows = 4

    ┌─────────────────────────────────────────┐
    │  P     I    N                          │
    │  A   L S  I G                          │
    │  Y A   H R                              │
    │  P     I                                │
    │                                         │
    │  行号轨迹:                               │
    │  字符: P A Y P A L I S H I R I N G     │
    │  行号: 0 1 2 3 2 1 0 1 2 3 2 1 0 1 2   │
    │  方向: ↓ ↓ ↓ ↑ ↑ ↑ ↑ ↓ ↓ ↓ ↑ ↑ ↑ ↑ ↓  │
    │                                         │
    │  按行拼接:                               │
    │  row0: P  + I + N          = "PIN"     │
    │  row1: A  + L + S + I + G  = "ALSIG"   │
    │  row2: Y  + A + H + R      = "YAHR"    │
    │  row3: P  + I              = "PI"      │
    │                                         │
    │  结果: "PIN" + "ALSIG" + "YAHR" + "PI" │
    │       = "PINALSIGYAHRPI"               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)，n 为 s 的长度。
空间复杂度：O(n)，rows 数组与结果串的总字符数。
"""

if __name__ == "__main__":
    test()
