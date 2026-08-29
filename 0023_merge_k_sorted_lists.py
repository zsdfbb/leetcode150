"""
LeetCode 23. 合并K个升序链表 (Merge k Sorted Lists)

题目描述：
给你一个链表数组，每个链表都已经按升序排列。请你将所有链表合并到一个升序链表中。

示例：
输入：lists = [[1,4,5],[1,3,4],[2,6]]
输出：[1,1,2,3,4,4,5,6]
"""

from typing import Optional, List
import heapq


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def mergeKLists(self, lists: List[Optional[ListNode]]) -> Optional[ListNode]:
        heap = []
        for i, node in enumerate(lists):
            if node:
                heapq.heappush(heap, (node.val, i, node))

        dummy = ListNode(0)
        current = dummy
        idx = len(lists)

        while heap:
            val, i, node = heapq.heappop(heap)
            current.next = node
            current = current.next
            if node.next:
                idx += 1
                heapq.heappush(heap, (node.next.val, idx, node.next))

        return dummy.next


def create_list(arr):
    dummy = ListNode(0)
    current = dummy
    for val in arr:
        current.next = ListNode(val)
        current = current.next
    return dummy.next


def to_list(head):
    result = []
    while head:
        result.append(head.val)
        head = head.next
    return result


def test():
    s = Solution()
    lists = [create_list([1,4,5]), create_list([1,3,4]), create_list([2,6])]
    result = to_list(s.mergeKLists(lists))
    assert result == [1,1,2,3,4,4,5,6]
    print("✓ 测试通过!")


"""
===== 思路讲解 =====

核心思想：
使用最小堆维护K个链表的当前头节点，每次弹出最小值，然后将该链表的下一个节点入堆。

图示：

    lists = [[1,4,5], [1,3,4], [2,6]]

    ┌─────────────────────────────────────────┐
    │  初始堆：                               │
    │  [(1, 0, node1), (1, 1, node2), (2, 2, node3)]│
    │                                          │
    │  弹出 (1, 0) → 结果: [1]               │
    │  堆: [(1, 1), (2, 2), (4, 0)]          │
    │                                          │
    │  弹出 (1, 1) → 结果: [1, 1]            │
    │  堆: [(2, 2), (3, 1), (4, 0)]          │
    │                                          │
    │  弹出 (2, 2) → 结果: [1, 1, 2]         │
    │  堆: [(3, 1), (4, 0), (6, 2)]          │
    │                                          │
    │  弹出 (3, 1) → 结果: [1, 1, 2, 3]     │
    │  堆: [(4, 0), (4, 1), (6, 2)]          │
    │                                          │
    │  弹出 (4, 0) → 结果: [1, 1, 2, 3, 4]  │
    │  堆: [(4, 1), (5, 0), (6, 2)]          │
    │                                          │
    │  ... 继续直到堆为空                      │
    │                                          │
    │  最终结果: [1, 1, 2, 3, 4, 4, 5, 6]    │
    └─────────────────────────────────────────┘

时间复杂度：O(N log K)，N是所有节点总数，K是链表数
空间复杂度：O(K)，堆的大小
"""

if __name__ == "__main__":
    test()
