"""
LeetCode 191. 位1的个数 (Number of 1 Bits)

题目描述：
编写一个函数，输入是一个无符号整数（以二进制串的形式），返回其二进制表达式中数字位数为 '1' 的个数。

示例：
输入：n = 11 (二进制为 1011)
输出：3
"""


class Solution:
    def hammingWeight(self, n: int) -> int:
        count = 0
        while n:
            count += 1
            n &= n - 1
        return count


def test():
    s = Solution()

    # 测试1
    assert s.hammingWeight(11) == 3
    print("✓ 测试1通过: 11 (1011) -> 3")

    # 测试2
    assert s.hammingWeight(128) == 1
    print("✓ 测试2通过: 128 (10000000) -> 1")

    # 测试3
    assert s.hammingWeight(2147483645) == 30
    print("✓ 测试3通过: 2147483645 -> 30")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
Brian Kernighan 算法。n & (n-1) 会清除最右边的 1。

图示：

    n = 11 (二进制: 1011)

    ┌─────────────────────────────────────────┐
    │  n = 1011, n-1 = 1010                 │
    │  n & (n-1) = 1010, count = 1          │
    │                                          │
    │  n = 1010, n-1 = 1001                 │
    │  n & (n-1) = 1000, count = 2          │
    │                                          │
    │  n = 1000, n-1 = 0111                 │
    │  n & (n-1) = 0000, count = 3          │
    │                                          │
    │  n = 0, 结束                            │
    │  结果 = 3                               │
    └─────────────────────────────────────────┘

时间复杂度：O(1)（最多32次循环）
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
