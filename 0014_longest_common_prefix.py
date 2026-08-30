"""
LeetCode 14. 最长公共前缀 (Longest Common Prefix)

题目描述：
编写一个函数来查找字符串数组中的最长公共前缀。
如果不存在公共前缀，返回空字符串 ""。

示例：
输入：strs = ["flower","flow","flight"]
输出："fl"

输入：strs = ["dog","racecar","car"]
输出：""
解释：输入不存在公共前缀。
"""

from typing import List


class Solution:
    def longestCommonPrefix(self, strs: List[str]) -> str:
        if not strs:
            return ""

        for i in range(len(strs[0])):
            c = strs[0][i]
            for s in strs[1:]:
                if i >= len(s) or s[i] != c:
                    return strs[0][:i]
        return strs[0]


def test():
    s = Solution()
    assert s.longestCommonPrefix(["flower", "flow", "flight"]) == "fl"
    print("✓ 测试1通过")
    assert s.longestCommonPrefix(["dog", "racecar", "car"]) == ""
    print("✓ 测试2通过")
    assert s.longestCommonPrefix(["interspace", "interstellar", "interstate"]) == "inters"
    print("✓ 测试3通过")
    assert s.longestCommonPrefix([]) == ""
    print("✓ 测试4通过: 空数组边界")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
纵向扫描。依次比较所有字符串的第 i 个字符，一旦出现不一致，立即返回前缀。

图示：

    strs = ["flower", "flow", "flight"]

    ┌─────────────────────────────────────────┐
    │  位置 i:   0   1   2   3   4   5      │
    │  flower:   f   l   o   w   e   r      │
    │  flow  :   f   l   o   w              │
    │  flight:   f   l   i   g   h   t      │
    │                                         │
    │  i=0: f==f==f → 继续                  │
    │  i=1: l==l==l → 继续                  │
    │  i=2: o==o vs i ✗ → 返回 "fl"        │
    └─────────────────────────────────────────┘

    比较顺序：把第一个字符串作为基准，逐列向下比对所有其他字符串。

时间复杂度：O(S)，S 是所有字符串的字符总数（最坏情况每个字符都比到末尾）。
空间复杂度：O(1)（除了返回值外不使用额外空间）。
"""

if __name__ == "__main__":
    test()
