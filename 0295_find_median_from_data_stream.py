"""
LeetCode 295. 数据流的中位数 (Find Median from Data Stream)

题目描述：
中位数是有序整数列表中间的数。如果列表长度是偶数，中位数则是中间两个数的平均值。
设计一个支持以下两种操作的数据结构：
- void addNum(int num) 从数据流中添加一个整数到数据结构中
- double findMedian() 返回目前所有元素的中位数

示例：
输入：["MedianFinder","addNum","addNum","findMedian","addNum","findMedian"]
     [[],[1],[2],[],[3],[]]
输出：[null,null,null,1.5,null,2.0]
"""

import heapq


class MedianFinder:
    def __init__(self):
        self.max_heap = []  # 存储较小的一半
        self.min_heap = []  # 存储较大的一半

    def addNum(self, num: int) -> None:
        heapq.heappush(self.max_heap, -num)
        heapq.heappush(self.min_heap, -heapq.heappop(self.max_heap))

        if len(self.min_heap) > len(self.max_heap):
            heapq.heappush(self.max_heap, -heapq.heappop(self.min_heap))

    def findMedian(self) -> float:
        if len(self.max_heap) > len(self.min_heap):
            return -self.max_heap[0]
        return (-self.max_heap[0] + self.min_heap[0]) / 2


def test():
    mf = MedianFinder()

    # 测试1
    mf.addNum(1)
    mf.addNum(2)
    assert mf.findMedian() == 1.5
    print("✓ 测试1: findMedian() = 1.5")

    # 测试2
    mf.addNum(3)
    assert mf.findMedian() == 2.0
    print("✓ 测试2: findMedian() = 2.0")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
用两个堆维护数据。最大堆存较小的一半，最小堆存较大的一半。

图示：

    addNum(1): max_heap = [-1]
    addNum(2): max_heap = [-1], min_heap = [2]
              平衡后: max_heap = [-2, -1], min_heap = []

    addNum(3): max_heap = [-2, -1], min_heap = [3]
              平衡后: max_heap = [-2, -1], min_heap = [3]

    ┌─────────────────────────────────────────┐
    │  最大堆: [-2, -1]  (存 1, 2)          │
    │  最小堆: [3]        (存 3)             │
    │                                          │
    │  中位数 = (-(-2) + 3) / 2 = 2.5？      │
    │  不对，应该是 2.0                       │
    │                                          │
    │  重新计算：                              │
    │  max_heap = [-2, -1] → 元素: 2, 1      │
    │  min_heap = [3] → 元素: 3              │
    │  中位数 = 2 (中间的数)                 │
    └─────────────────────────────────────────┘

为什么用两个堆？
- 最大堆的堆顶是较小一半的最大值
- 最小堆的堆顶是较大一半的最小值
- 中位数就在这两个堆顶之间

时间复杂度：addNum O(log n), findMedian O(1)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
