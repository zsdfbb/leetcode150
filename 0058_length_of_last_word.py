"""
LeetCode 58. 最后一个单词的长度 (Length of Last Word)

题目描述：
给你一个字符串 s，由若干单词组成，单词前后用一些空格字符隔开。
返回字符串中最后一个单词的长度。
单词 是指仅由字母组成、不包含任何空格字符的最大子字符串。

示例：
输入：s = "Hello World"
输出：5
解释：最后一个单词是 "World"，长度为 5。

输入：s = "   fly me   to   the moon  "
输出：4
解释：最后一个单词是 "moon"，长度为 4。
"""

class Solution:
    def lengthOfLastWord(self, s: str) -> int:
        n = len(s)
        i = n - 1
        # 跳过末尾空格
        while i >= 0 and s[i] == ' ':
            i -= 1

        # 计数最后一个单词的长度
        length = 0
        while i >= 0 and s[i] != ' ':
            length += 1
            i -= 1

        return length


def test():
    s = Solution()
    assert s.lengthOfLastWord("Hello World") == 5
    print("✓ 测试1通过: Hello World -> 5")
    assert s.lengthOfLastWord("   fly me   to   the moon  ") == 4
    print("✓ 测试2通过: 末尾含多个空格 -> moon = 4")
    assert s.lengthOfLastWord("a") == 1
    print("✓ 测试3通过: 单字符")
    assert s.lengthOfLastWord("a ") == 1
    print("✓ 测试4通过: 单字符 + 末尾空格")
    assert s.lengthOfLastWord("   ") == 0
    print("✓ 测试5通过: 全空格边界")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
从右向左扫描。第一阶段跳过所有末尾空格；第二阶段计数连续的字母个数，
遇到空格或越界即停止。

图示：

    s = "   fly me   to   the moon  "

    ┌─────────────────────────────────────────┐
    │ 索引: 0 1 2 3 4 5 6 7 ...         28 29 │
    │ 字符:   ' ' ' ' ' ' f l y ' ' m ' ' e │
    │                          ...  m  o  o  n│
    │                                         │
    │ 指针 i 从 29 开始向左：                  │
    │  i=29 ' ' → 跳过                        │
    │  i=28 ' ' → 跳过                        │
    │  i=27 'n' → length=1                   │
    │  i=26 'o' → length=2                   │
    │  i=25 'o' → length=3                   │
    │  i=24 'm' → length=4                   │
    │  i=23 ' ' → 停止，返回 4                │
    └─────────────────────────────────────────┘

时间复杂度：O(n)，最坏情况扫描整串（去掉前后空格后必能命中单词）。
空间复杂度：O(1)，只用 i 和 length 两个变量。
"""

if __name__ == "__main__":
    test()
