"""
LeetCode 394. 字符串解码 (Decode String)

题目描述：
给定一个经过编码的字符串，返回它解码后的字符串。
编码规则：k[encoded_string]，表示其中的 encoded_string 正好重复 k 次。

示例：
输入：s = "3[a2[c]]"
输出："accaccacc"
"""


class Solution:
    def decodeString(self, s: str) -> str:
        stack = []
        current_num = 0
        current_str = ""

        for char in s:
            if char.isdigit():
                current_num = current_num * 10 + int(char)
            elif char == '[':
                stack.append((current_str, current_num))
                current_str = ""
                current_num = 0
            elif char == ']':
                prev_str, num = stack.pop()
                current_str = prev_str + current_str * num
            else:
                current_str += char

        return current_str


def test():
    s = Solution()
    assert s.decodeString("3[a2[c]]") == "accaccacc"
    print("✓ 测试1通过")
    assert s.decodeString("2[abc]3[cd]ef") == "abcabccdcdcdef"
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
用栈保存嵌套的字符串和数字。

图示：

    s = "3[a2[c]]"

    ┌─────────────────────────────────────────┐
    │  遇到 '3': num=3                       │
    │  遇到 '[': push ("", 3), 清空         │
    │  遇到 'a': current_str="a"            │
    │  遇到 '2': num=2                       │
    │  遇到 '[': push ("a", 2), 清空        │
    │  遇到 'c': current_str="c"            │
    │  遇到 ']': pop ("a", 2)               │
    │          current_str = "a" + "c"*2 = "acc"│
    │  遇到 ']': pop ("", 3)                │
    │          current_str = "" + "acc"*3    │
    │          = "accaccacc"                 │
    │                                          │
    │  结果: "accaccacc"                     │
    └─────────────────────────────────────────┘

时间复杂度：O(n × maxK^d)，d是嵌套深度
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
