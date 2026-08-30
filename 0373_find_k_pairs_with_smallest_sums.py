"""
LeetCode 373. 查找和最小的 K 对数字 (Find K Pairs with Smallest Sums)

题目描述：
给定两个以非递减顺序排列的整数数组 nums1 和 nums2，以及一个整数 k。
定义一对值 (u,v)，其中第一个元素来自 nums1，第二个元素来自 nums2。
请找到和最小的 k 个数对 (u1,v1), (u2,v2) ... (uk,vk)，按和的大小升序返回。

示例：
输入：nums1 = [1,7,11], nums2 = [2,4,6], k = 3
输出：[[1,2],[1,4],[1,6]]
解释：返回的前 3 对数对是 [1,2],[1,4],[1,6]。

输入：nums1 = [1,1,2], nums2 = [1,2,3], k = 2
输出：[[1,1],[1,1]]
"""

from typing import List
import heapq


class Solution:
    def kSmallestPairs(self, nums1: List[int], nums2: List[int], k: int) -> List[List[int]]:
        m, n = len(nums1), len(nums2)
        if m == 0 or n == 0 or k == 0:
            return []

        # 堆元素：(和, i, j)，其中 i 是 nums1 下标，j 是 nums2 下标
        heap = [(nums1[0] + nums2[0], 0, 0)]
        visited = {(0, 0)}
        result = []

        while heap and len(result) < k:
            s, i, j = heapq.heappop(heap)
            result.append([nums1[i], nums2[j]])
            # 推进 nums2 的下标 (i, j+1)
            if j + 1 < n and (i, j + 1) not in visited:
                heapq.heappush(heap, (nums1[i] + nums2[j + 1], i, j + 1))
                visited.add((i, j + 1))
            # 推进 nums1 的下标 (i+1, j)
            if i + 1 < m and (i + 1, j) not in visited:
                heapq.heappush(heap, (nums1[i + 1] + nums2[j], i + 1, j))
                visited.add((i + 1, j))

        return result


def test():
    s = Solution()
    # 官方用例 1
    result = s.kSmallestPairs([1,7,11], [2,4,6], 3)
    assert result == [[1,2],[1,4],[1,6]]
    print("✓ 测试1通过: [1,7,11]x[2,4,6] k=3 = [[1,2],[1,4],[1,6]]")

    # 官方用例 2
    result = s.kSmallestPairs([1,1,2], [1,2,3], 2)
    assert result == [[1,1],[1,1]]
    print("✓ 测试2通过: [1,1,2]x[1,2,3] k=2 = [[1,1],[1,1]]")

    # k 超过总对数
    result = s.kSmallestPairs([1,2], [3], 10)
    assert result == [[1,3],[2,3]]
    print("✓ 测试3通过: k 超出范围 = 全部对")

    # 边界：k=0
    result = s.kSmallestPairs([1,2], [3,4], 0)
    assert result == []
    print("✓ 测试4通过: k=0 = []")

    # 边界：nums1 为空
    result = s.kSmallestPairs([], [1,2], 3)
    assert result == []
    print("✓ 测试5通过: nums1 空 = []")

    # 边界：nums2 为空
    result = s.kSmallestPairs([1,2], [], 3)
    assert result == []
    print("✓ 测试6通过: nums2 空 = []")

    # 边界：两数组都空
    result = s.kSmallestPairs([], [], 3)
    assert result == []
    print("✓ 测试7通过: 双空 = []")

    # 较大用例：取 5 个
    # 候选 (i,j) 及和：
    #   (0,0)=2, (0,1)=3, (1,0)=2, (1,1)=3, (0,2)=4, (2,0)=3, (1,2)=4, (2,1)=4, (2,2)=5
    # 前 5 个最小和依次为 2,2,3,3,3
    result = s.kSmallestPairs([1,1,2], [1,2,3], 5)
    assert result == [[1,1],[1,1],[1,2],[1,2],[2,1]]
    print("✓ 测试8通过: k=5 = 5 个最小对")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
最小堆 (BFS 风格)。nums1[i]+nums2[j] 的"和矩阵"每一行、每一列都是
递增的，因此 (i, j) 弹出后，下一个候选一定是 (i, j+1) 或 (i+1, j)。

为什么是这两个？
    ┌─────────────────────────────────────────────┐
    │  假设当前堆顶 = (i, j)。                       │
    │  与它相邻且未被探索的格子只有：              │
    │    (i, j+1) — 同 i 行的下一个                │
    │    (i+1, j) — 同 j 列的下一个                │
    │  其余格子都被更小的和覆盖。                  │
    └─────────────────────────────────────────────┘

初始化：
    把 (0, 0) 入堆。维护 visited 集合避免重复入堆
    （(i, j+1) 和 (i+1, j) 可能在另一条路径上再次产生）。

图示（nums1=[1,7,11], nums2=[2,4,6]）：

    和矩阵：
    ┌─────────────────────────────────────────────┐
    │        nums2[0]=2  nums2[1]=4  nums2[2]=6  │
    │  n1[0]=1     3         5         7          │
    │  n1[1]=7     9        11        13          │
    │  n1[2]=11   13        15        17          │
    └─────────────────────────────────────────────┘

    取出前 k=3 个最小和：
      1. (3, i=0, j=0) → [1,2]
         推入 (5, 0, 1), (8, 1, 0)
      2. (5, i=0, j=1) → [1,4]
         推入 (7, 0, 2)
      3. (7, i=0, j=2) → [1,6]

时间复杂度：O(k log k)
空间复杂度：O(k) — 堆 + visited
"""

if __name__ == "__main__":
    test()