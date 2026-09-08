"""
LeetCode 72. 编辑距离 (Edit Distance)

题目描述：
给你两个单词 word1 和 word2，请返回将 word1 转换成 word2 所使用的最少操作数。
你可以对一个单词进行三种操作：插入一个字符、删除一个字符、替换一个字符。

示例：
输入：word1 = "horse", word2 = "ros"
输出：3
解释：horse -> rorse (替换) -> rose (删除) -> ros (删除)
"""

class Solution:
    def minDistance(self, word1: str, word2: str) -> int:
        m, n = len(word1), len(word2)
        dp = [[0] * (n + 1) for _ in range(m + 1)]
        
        for i in range(m+1):
            dp[i][0] = i # 相当于每次都是删除

        for j in range(n+1):
            dp[0][j] = j # 相当于每次都是插入

        for i in range(1, m+1):
            for j in range(1, n+1):
                if word1[i-1] == word2[j-1]:
                    dp[i][j] = dp[i-1][j-1]
                else:
                    dp[i][j] = 1 + min(dp[i-1][j-1], dp[i-1][j], dp[i][j-1])
        return dp[m][n]
 

    def minDistance_V1(self, word1: str, word2: str) -> int:
        m, n = len(word1), len(word2)
        dp = [[0] * (n + 1) for _ in range(m + 1)]

        for i in range(m + 1):
            dp[i][0] = i
        for j in range(n + 1):
            dp[0][j] = j

        for i in range(1, m + 1):
            for j in range(1, n + 1):
                if word1[i-1] == word2[j-1]:
                    dp[i][j] = dp[i-1][j-1]
                else:
                    dp[i][j] = 1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1])

        return dp[m][n]


def test():
    s = Solution()
    assert s.minDistance("horse", "ros") == 3
    print("✓ 测试1通过: horse -> ros = 3")
    assert s.minDistance("intention", "execution") == 5
    print("✓ 测试2通过: intention -> execution = 5")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
二维动态规划。dp[i][j] 表示 word1[0:i] 转换成 word2[0:j] 的最少操作数。

图示：

    word1 = "horse", word2 = "ros"

    dp 表格（行=word1，列=word2）：

    ┌─────────────────────────────────────────┐
    │      ""  r   o   s                     │
    │  ""  0   1   2   3                     │
    │  h   1   1   2   3                     │
    │  o   2   2   1   2                     │
    │  r   3   2   2   2                     │
    │  s   4   3   3   2                     │
    │  e   5   4   4   3                     │
    └─────────────────────────────────────────┘

    状态转移：
    ┌─────────────────────────────────────────┐
    │  如果 word1[i] == word2[j]:            │
    │      dp[i][j] = dp[i-1][j-1] (不用操作)│
    │                                          │
    │  否则：                                  │
    │      dp[i][j] = 1 + min(               │
    │          dp[i-1][j],    ← 删除          │
    │          dp[i][j-1],    ← 插入          │
    │          dp[i-1][j-1]   ← 替换          │
    │      )                                   │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(m × n)
"""

if __name__ == "__main__":
    test()
