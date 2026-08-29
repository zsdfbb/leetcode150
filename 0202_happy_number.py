"""
LeetCode 202. 快乐数 (Happy Number)

题目描述：
编写一个算法来判断一个数 n 是否是快乐数。
快乐数定义：对于一个正整数，每一次将该数替换为它每个位置上的数字的平方和，
然后这个过程最终为 1。如果为 1，那么这个数就是快乐数。

示例：
输入：n = 19
输出：true
"""


class Solution:
    def isHappy(self, n: int) -> bool:
        def get_next(num):
            total = 0
            while num > 0:
                num, digit = divmod(num, 10)
                total += digit * digit
            return total

        slow = n
        fast = get_next(n)

        while fast != 1 and slow != fast:
            slow = get_next(slow)
            fast = get_next(get_next(fast))

        return fast == 1


def test():
    s = Solution()
    assert s.isHappy(19) == True
    print("✓ 测试1通过")
    assert s.isHappy(2) == False
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
快慢指针。如果不是快乐数，会进入循环。

图示：

    n = 19

    ┌─────────────────────────────────────────┐
    │  19 → 1²+9² = 82                      │
    │  82 → 8²+2² = 68                      │
    │  68 → 6²+8² = 100                     │
    │  100 → 1²+0²+0² = 1  ✓ 快乐数！     │
    └─────────────────────────────────────────┘

    非快乐数例子 (n=2):
    ┌─────────────────────────────────────────┐
    │  2 → 4 → 16 → 37 → 58 → 89 → 145     │
    │  → 42 → 20 → 4 → ... (循环)           │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
