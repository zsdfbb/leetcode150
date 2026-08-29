"""
LeetCode 347. 前 K 个高频元素 (Top K Frequent Elements)

题目描述：
给你一个整数数组 nums 和一个整 k，请你返回其中出现频率前 k 高的元素。

示例：
输入：nums = [1,1,1,2,2,3], k = 2
输出：[1,2]
"""

from typing import List
from collections import Counter
import heapq


class Solution:
    def topKFrequent(self, nums: List[int], k: int) -> List[int]:
        count = Counter(nums)
        return heapq.nlargest(k, count.keys(), key=count.get)


def test():
    s = Solution()
    result = sorted(s.topKFrequent([1,1,1,2,2,3], 2))
    assert result == [1, 2]
    print("✓ 测试1通过")
    result = sorted(s.topKFrequent([1], 1))
    assert result == [1]
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
使用Counter统计频率，然后用堆获取前K个高频元素。

图示：

    nums = [1, 1, 1, 2, 2, 3], k = 2

    ┌─────────────────────────────────────────┐
    │  频率统计：                             │
    │  {1: 3, 2: 2, 3: 1}                    │
    │                                          │
    │  使用最大堆或nlargest：                 │
    │  按频率排序 → [1, 2, 3]                │
    │  取前2个 → [1, 2]                      │
    └─────────────────────────────────────────┘

时间复杂度：O(n log k)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
