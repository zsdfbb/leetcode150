"""
LeetCode 290. 单词规律 (Word Pattern)

题目描述：
给定一种规律 pattern 和一个字符串 s，判断 s 是否遵循相同的规律。
这里的规律指完全匹配，即 pattern 中的每个字母对应 s 中的一个单词。

示例：
输入：pattern = "abba", s = "dog cat cat dog"
输出：true
"""

class Solution:
    def wordPattern(self, pattern: str, s: str) -> bool:
        words = s.split()
        if len(pattern) != len(words):
            return False

        char_to_word = {}
        word_to_char = {}

        for c, w in zip(pattern, words):
            if c in char_to_word:
                if char_to_word[c] != w:
                    return False
            else:
                char_to_word[c] = w

            if w in word_to_char:
                if word_to_char[w] != c:
                    return False
            else:
                word_to_char[w] = c

        return True


def test():
    s = Solution()

    # 测试1
    assert s.wordPattern("abba", "dog cat cat dog") == True
    print('✓ 测试1通过: "abba" 匹配 "dog cat cat dog"')

    # 测试2
    assert s.wordPattern("abba", "dog cat cat fish") == False
    print('✓ 测试2通过: 不匹配')

    # 测试3
    assert s.wordPattern("aaaa", "dog cat cat dog") == False
    print('✓ 测试3通过: 长度相同但不匹配')

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
与同构字符串类似，建立字母和单词之间的双向映射。

图示：

    pattern = "abba", s = "dog cat cat dog"

    ┌─────────────────────────────┐
    │  a → dog                    │
    │  b → cat                    │
    │  b → cat (一致)             │
    │  a → dog (一致)             │
    │                             │
    │  双向映射一致 ✓             │
    └─────────────────────────────┘

    pattern = "abba", s = "dog cat cat fish"

    ┌─────────────────────────────┐
    │  a → dog                    │
    │  b → cat                    │
    │  b → cat (一致)             │
    │  a → fish (冲突！a之前是dog)│
    └─────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(k)，k = pattern 中不同字符数
"""

if __name__ == "__main__":
    test()
