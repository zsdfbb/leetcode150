"""
LeetCode 24. 两两交换链表中的节点 (Swap Nodes in Pairs)

题目描述：
给你一个链表，两两交换其中相邻的节点，并返回交换后的链表。
你不能只是单纯的改变节点内部的值，而是需要实际的进行节点交换。

示例：
输入：head = [1,2,3,4]
输出：[2,1,4,3]
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def swapPairs(self, head: Optional[ListNode]) -> Optional[ListNode]:
        dummy = ListNode(0, head)
        prev = dummy

        while prev.next and prev.next.next:
            first = prev.next
            second = first.next

            first.next = second.next
            second.next = first
            prev.next = second

            prev = first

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
    head = create_list([1,2,3,4])
    result = to_list(s.swapPairs(head))
    assert result == [2,1,4,3]
    print("✓ 测试1通过")

    head = create_list([1,2,3])
    result = to_list(s.swapPairs(head))
    assert result == [2,1,3]
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
用哑节点简化头节点处理，每次交换两个相邻节点。

图示：

    1 → 2 → 3 → 4

    ┌─────────────────────────────────────────┐
    │  dummy → 1 → 2 → 3 → 4                │
    │  prev   first second                   │
    │                                          │
    │  交换 1 和 2:                           │
    │  dummy → 2 → 1 → 3 → 4                │
    │  prev = 1                               │
    │                                          │
    │  交换 3 和 4:                           │
    │  dummy → 2 → 1 → 4 → 3                │
    │                                          │
    │  结果: [2, 1, 4, 3]                    │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
