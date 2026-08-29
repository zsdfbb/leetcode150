"""
LeetCode 50. Pow(x, n) (Pow(x, n))

题目描述：
实现 pow(x, n)，即计算 x 的 n 次幂函数。

示例：
输入：x = 2.00000, n = 10
输出：1024.00000
"""


class Solution:
    def myPow(self, x: float, n: int) -> float:
        if n < 0:
            x = 1 / x
            n = -n

        result = 1.0
        while n:
            if n % 2 == 1:
                result *= x
            x *= x
            n //= 2

        return result


def test():
    s = Solution()

    # 测试1
    assert abs(s.myPow(2.0, 10) - 1024.0) < 1e-9
    print("✓ 测试1通过: 2^10 = 1024")

    # 测试2
    assert abs(s.myPow(2.1, 3) - 9.261) < 1e-9
    print("✓ 测试2通过: 2.1^3 = 9.261")

    # 测试3
    assert abs(s.myPow(2.0, -2) - 0.25) < 1e-9
    print("✓ 测试3通过: 2^(-2) = 0.25")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
快速幂。将 n 表示为二进制，利用 x^(2^k) 的性质。

图示：

    x = 2, n = 10 (二进制: 1010)

    ┌─────────────────────────────────────────┐
    │  n = 10 = 1010 (二进制)                │
    │  2^10 = 2^8 * 2^2                      │
    │                                          │
    │  过程：                                 │
    │  result = 1                             │
    │  n 是偶数，不乘 result                 │
    │  x = 2^2 = 4, n = 5                    │
    │                                          │
    │  n 是奇数，result *= 4 = 4             │
    │  x = 4^2 = 16, n = 2                   │
    │                                          │
    │  n 是偶数，不乘 result                 │
    │  x = 16^2 = 256, n = 1                 │
    │                                          │
    │  n 是奇数，result *= 256 = 1024       │
    │  n = 0, 结束                            │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
