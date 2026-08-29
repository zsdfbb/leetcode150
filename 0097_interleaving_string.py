"""
LeetCode 97. 交错字符串 (Interleaving String)

题目描述：
给定三个字符串 s1、s2、s3，请你帮忙验证 s3 是否是由 s1 和 s2 交错形成的。
交错：s3 的所有字符都来自 s1 和 s2，且 s1 和 s2 的字符在 s3 中交替出现。

示例：
输入：s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac"
输出：true
"""

class Solution:
    def isInterleave(self, s1: str, s2: str, s3: str) -> bool:
        if len(s1) + len(s2) != len(s3):
            return False

        m, n = len(s1), len(s2)
        dp = [[False] * (n + 1) for _ in range(m + 1)]
        dp[0][0] = True

        for i in range(1, m + 1):
            dp[i][0] = dp[i-1][0] and s1[i-1] == s3[i-1]

        for j in range(1, n + 1):
            dp[0][j] = dp[0][j-1] and s2[j-1] == s3[j-1]

        for i in range(1, m + 1):
            for j in range(1, n + 1):
                dp[i][j] = (dp[i-1][j] and s1[i-1] == s3[i+j-1]) or \
                           (dp[i][j-1] and s2[j-1] == s3[i+j-1])

        return dp[m][n]


def test():
    s = Solution()
    assert s.isInterleave("aabcc", "dbbca", "aadbbcbcac") == True
    print("✓ 测试1通过")
    assert s.isInterleave("aabcc", "dbbca", "aadbbbaccc") == False
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
二维DP。dp[i][j] 表示 s1 的前 i 个字符和 s2 的前 j 个字符能否交错形成 s3 的前 i+j 个字符。

图示：

    s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac"

    ┌─────────────────────────────────────────┐
    │  检查 s3 的每个字符来自 s1 还是 s2     │
    │                                          │
    │  s3[0]='a' ← s1[0]='a' ✓              │
    │  s3[1]='a' ← s1[1]='a' ✓              │
    │  s3[2]='d' ← s2[0]='d' ✓              │
    │  s3[3]='b' ← s2[1]='b' ✓              │
    │  s3[4]='b' ← s2[2]='b' ✓              │
    │  s3[5]='c' ← s1[2]='c' ✓              │
    │  ...                                     │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(m × n)
"""

if __name__ == "__main__":
    test()
