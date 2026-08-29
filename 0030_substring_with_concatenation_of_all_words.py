"""
LeetCode 30. 串联所有单词的子串 (Substring with Concatenation of All Words)

题目描述：
给定一个字符串 s 和一个字符串数组 words。words 中所有字符串长度相同。
s 中的串联子串是指一个包含 words 中所有字符串以任意顺序排列连接起来的子串。
返回所有串联子串的起始索引。

示例：
输入：s = "barfoothefoobarman", words = ["foo","bar"]
输出：[0,9]
"""

from typing import List
from collections import Counter


class Solution:
    def findSubstring(self, s: str, words: List[str]) -> List[int]:
        if not s or not words:
            return []

        word_len = len(words[0])
        num_words = len(words)
        total_len = word_len * num_words
        word_count = Counter(words)
        result = []

        for i in range(word_len):
            left = i
            curr_count = {}
            count = 0

            for j in range(i, len(s) - word_len + 1, word_len):
                word = s[j:j + word_len]

                if word in word_count:
                    curr_count[word] = curr_count.get(word, 0) + 1
                    count += 1

                    while curr_count[word] > word_count[word]:
                        left_word = s[left:left + word_len]
                        curr_count[left_word] -= 1
                        count -= 1
                        left += word_len

                    if count == num_words:
                        result.append(left)
                else:
                    curr_count.clear()
                    count = 0
                    left = j + word_len

        return result


def test():
    s = Solution()

    # 测试1
    result = sorted(s.findSubstring("barfoothefoobarman", ["foo", "bar"]))
    assert result == [0, 9]
    print('✓ 测试1通过: "barfoothefoobarman", ["foo","bar"] -> [0,9]')

    # 测试2
    result = sorted(s.findSubstring("wordgoodgoodgoodbestword", ["word", "good", "best", "word"]))
    assert result == []
    print('✓ 测试2通过: 无匹配 -> []')

    # 测试3
    result = sorted(s.findSubstring("barfoofoobarthefoobarman", ["bar", "foo", "the"]))
    assert result == [6, 9, 12]
    print('✓ 测试3通过: [6,9,12]')

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
固定窗口大小的滑动窗口。窗口大小 = words 总长度。
对每个起始位置检查窗口内的单词是否匹配。

图示：

    s = "barfoothefoobarman", words = ["foo", "bar"]
    word_len = 3, num_words = 2, total_len = 6

    从位置0开始：
    ┌─────────────────────────────────────┐
    │  b a r f o o t h e f o o b a r m a n│
    │  [-----]                            │
    │  "bar" 在 words 中                  │
    │                                      │
    │  [-----]                            │
    │  "foo" 在 words 中                  │
    │  count = 2 = num_words              │
    │  添加索引 0                          │
    └─────────────────────────────────────┘

    从位置9开始：
    ┌─────────────────────────────────────┐
    │  b a r f o o t h e f o o b a r m a n│
    │           [-----]                   │
    │  "foo" 在 words 中                  │
    │                                      │
    │           [-----]                   │
    │  "bar" 在 words 中                  │
    │  count = 2 = num_words              │
    │  添加索引 9                          │
    └─────────────────────────────────────┘

优化：
- 由于 word_len 相同，只需尝试 word_len 个起始位置
- 每个起始位置用滑动窗口检查

时间复杂度：O(n * word_len)
空间复杂度：O(k)，k = words 中不同单词数
"""

if __name__ == "__main__":
    test()
