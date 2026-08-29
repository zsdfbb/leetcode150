"""
LeetCode 128. 最长连续序列 (Longest Consecutive Sequence)

题目描述：
给定一个未排序的整数数组 nums，找出数字连续的最长序列的长度。
要求算法的时间复杂度为 O(n)。

示例：
输入：nums = [100,4,200,1,3,2]
输出：4
解释：最长数字连续序列是 [1, 2, 3, 4]，长度为 4。
"""

from typing import List


class Solution:
    def longestConsecutive(self, nums: List[int]) -> int:
        num_set = set(nums)
        max_len = 0

        for num in num_set:
            if num - 1 not in num_set:
                current = num
                current_len = 1

                while current + 1 in num_set:
                    current += 1
                    current_len += 1

                max_len = max(max_len, current_len)

        return max_len


def test():
    s = Solution()

    # 测试1
    assert s.longestConsecutive([100, 4, 200, 1, 3, 2]) == 4
    print("✓ 测试1通过: [100,4,200,1,3,2] -> 4")

    # 测试2
    assert s.longestConsecutive([0, 3, 7, 2, 5, 8, 4, 6, 0, 1]) == 9
    print("✓ 测试2通过: [0,3,7,2,5,8,4,6,0,1] -> 9")

    # 测试3
    assert s.longestConsecutive([]) == 0
    print("✓ 测试3通过: [] -> 0")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
只有当 num 是序列起点（num-1 不在集合中）时才开始计数。
这样确保每个元素只被访问一次。

图示：

    nums = [100, 4, 200, 1, 3, 2]

    ┌─────────────────────────────────────────┐
    │  num_set = {1, 2, 3, 4, 100, 200}      │
    │                                          │
    │  检查每个数是否是序列起点：              │
    │  100: 99 不在 → 是起点                  │
    │        101 不在 → 长度 = 1              │
    │                                          │
    │  4: 3 在 → 不是起点，跳过              │
    │                                          │
    │  200: 199 不在 → 是起点                │
    │         201 不在 → 长度 = 1            │
    │                                          │
    │  1: 0 不在 → 是起点                     │
    │      2 在 → 长度 = 2                    │
    │      3 在 → 长度 = 3                    │
    │      4 在 → 长度 = 4                    │
    │      5 不在 → 结束                      │
    │                                          │
    │  最大长度 = 4                            │
    └─────────────────────────────────────────┘

为什么只从起点开始？
- 避免重复计算
- 每个序列只被遍历一次
- 保证 O(n) 时间复杂度

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
