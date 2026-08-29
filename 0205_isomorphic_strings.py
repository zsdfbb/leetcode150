"""
LeetCode 205. 同构字符串 (Isomorphic Strings)

题目描述：
给定两个字符串 s 和 t，判断它们是否是同构的。
如果 s 中的字符可以被替换得到 t，则两个字符串是同构的。

示例：
输入：s = "egg", t = "add"
输出：true
"""

class Solution:
    def isIsomorphic(self, s: str, t: str) -> bool:
        if len(s) != len(t):
            return False

        s_to_t = {}
        t_to_s = {}

        for c1, c2 in zip(s, t):
            if c1 in s_to_t:
                if s_to_t[c1] != c2:
                    return False
            else:
                s_to_t[c1] = c2

            if c2 in t_to_s:
                if t_to_s[c2] != c1:
                    return False
            else:
                t_to_s[c2] = c1

        return True


def test():
    s = Solution()

    # 测试1
    assert s.isIsomorphic("egg", "add") == True
    print('✓ 测试1通过: "egg" 和 "add" 同构')

    # 测试2
    assert s.isIsomorphic("foo", "bar") == False
    print('✓ 测试2通过: "foo" 和 "bar" 不同构')

    # 测试3
    assert s.isIsomorphic("paper", "title") == True
    print('✓ 测试3通过: "paper" 和 "title" 同构')

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
双向映射。s→t 和 t→s 的映射必须一致。

图示：

    s = "egg", t = "add"

    ┌─────────────────────────────┐
    │  s: e → g → g              │
    │  t: a → d → d              │
    │                             │
    │  s_to_t: e→a, g→d          │
    │  t_to_s: a→e, d→g          │
    │                             │
    │  映射一致 ✓                 │
    └─────────────────────────────┘

    s = "foo", t = "bar"

    ┌─────────────────────────────┐
    │  s: f → o → o              │
    │  t: b → a → r              │
    │                             │
    │  s_to_t: f→b, o→a          │
    │  然后 o→r，但之前 o→a      │
    │  冲突！ ✗                   │
    └─────────────────────────────┘

为什么需要双向映射？
- 只检查 s→t：会把 "ab" 和 "aa" 判为同构（都是 a→a）
- 必须确保 t→s 也是一对一映射

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
