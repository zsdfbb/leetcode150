"""
LeetCode 139. 单词拆分 (Word Break)

题目描述：
给你一个字符串 s 和一个字符串列表 wordDict 作为字典。
如果可以利用字典中出现的一个或多个单词拼接出 s 则返回 true。

示例：
输入：s = "leetcode", wordDict = ["leet","code"]
输出：true
"""

from typing import List


class Solution:
    def wordBreak(self, s: str, wordDict: List[str]) -> bool:
        word_set = set(wordDict)
        dp = [False] * (len(s) + 1)
        dp[0] = True

        for i in range(1, len(s) + 1):
            for j in range(i):
                if dp[j] and s[j:i] in word_set:
                    dp[i] = True
                    break

        return dp[len(s)]


def test():
    s = Solution()
    assert s.wordBreak("leetcode", ["leet","code"]) == True
    print("✓ 测试1通过")
    assert s.wordBreak("applepenapple", ["apple","pen"]) == True
    print("✓ 测试2通过")
    assert s.wordBreak("catsandog", ["cats","dog","sand","and","cat"]) == False
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
动态规划。dp[i] 表示 s[0:i] 是否可以被拆分。

图示：

    s = "leetcode", wordDict = ["leet", "code"]

    ┌─────────────────────────────────────────┐
    │  dp[0] = True (空字符串)               │
    │                                          │
    │  dp[4] = True (s[0:4]="leet" 在字典)  │
    │  dp[8] = True (dp[4]=True 且           │
    │          s[4:8]="code" 在字典)         │
    │                                          │
    │  结果: dp[8] = True                     │
    └─────────────────────────────────────────┘

时间复杂度：O(n² × m)，n是s长度，m是平均单词长度
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
