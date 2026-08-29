"""
LeetCode 136. 只出现一次的数字 (Single Number)

题目描述：
给你一个非空整数数组 nums，除了某个元素只出现一次以外，其余每个元素均出现两次。
找出那个只出现了一次的元素。

示例：
输入：nums = [4,1,2,1,2]
输出：4
"""

from typing import List


class Solution:
    def singleNumber(self, nums: List[int]) -> int:
        result = 0
        for num in nums:
            result ^= num
        return result


def test():
    s = Solution()
    assert s.singleNumber([4,1,2,1,2]) == 4
    print("✓ 测试1通过")
    assert s.singleNumber([1]) == 1
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
异或运算。a ^ a = 0，a ^ 0 = a。所有成对的数异或后为0，剩下的就是唯一数。

图示：

    nums = [4, 1, 2, 1, 2]

    ┌─────────────────────────────────────────┐
    │  4 ^ 1 ^ 2 ^ 1 ^ 2                     │
    │  = 4 ^ (1 ^ 1) ^ (2 ^ 2)              │
    │  = 4 ^ 0 ^ 0                           │
    │  = 4                                   │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
