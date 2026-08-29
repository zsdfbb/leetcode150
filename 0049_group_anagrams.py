"""
LeetCode 49. 字母异位词分组 (Group Anagrams)

题目描述：
给你一个字符串数组，请你将字母异位词组合在一起。可以按任意顺序返回结果。
字母异位词是由重新排列源单词的所有字母得到的一个新单词。

示例：
输入：strs = ["eat","tea","tan","ate","nat","bat"]
输出：[["bat"],["nat","tan"],["ate","eat","tea"]]
"""

from typing import List
from collections import defaultdict


class Solution:
    def groupAnagrams(self, strs: List[str]) -> List[List[str]]:
        anagrams = defaultdict(list)

        for s in strs:
            key = ''.join(sorted(s))
            anagrams[key].append(s)

        return list(anagrams.values())


def test():
    s = Solution()

    # 测试1
    result = s.groupAnagrams(["eat","tea","tan","ate","nat","bat"])
    assert sorted([sorted(g) for g in result]) == sorted([["bat"],["nat","tan"],["ate","eat","tea"]])
    print("✓ 测试1通过")

    # 测试2
    assert s.groupAnagrams([""]) == [[""]]
    print("✓ 测试2通过")

    # 测试3
    assert s.groupAnagrams(["a"]) == [["a"]]
    print("✓ 测试3通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
将排序后的字符串作为 key，异位词会有相同的 key。

图示：

    strs = ["eat", "tea", "tan", "ate", "nat", "bat"]

    ┌─────────────────────────────────────────┐
    │  字符串    排序后    分组                │
    │  "eat"  → "aet"  → group["aet"]        │
    │  "tea"  → "aet"  → group["aet"]        │
    │  "tan"  → "ant"  → group["ant"]        │
    │  "ate"  → "aet"  → group["aet"]        │
    │  "nat"  → "ant"  → group["ant"]        │
    │  "bat"  → "abt"  → group["abt"]        │
    └─────────────────────────────────────────┘

    结果：
    group["aet"] = ["eat", "tea", "ate"]
    group["ant"] = ["tan", "nat"]
    group["abt"] = ["bat"]

    返回: [["eat","tea","ate"], ["tan","nat"], ["bat"]]

为什么有效？
- 异位词的定义：包含相同字符，只是顺序不同
- 排序后，异位词会变成相同的字符串
- 用排序结果作为 key，可以将异位词分组

时间复杂度：O(n × k × log k)，n 是字符串数量，k 是最大字符串长度
空间复杂度：O(n × k)
"""

if __name__ == "__main__":
    test()
