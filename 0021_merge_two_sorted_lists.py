"""
LeetCode 21. 合并两个有序链表 (Merge Two Sorted Lists)

题目描述：
将两个升序链表合并为一个新的升序链表并返回。新链表是通过拼接给定的两个链表的所有节点组成的。

示例：
输入：l1 = [1,2,4], l2 = [1,3,4]
输出：[1,1,2,3,4,4]
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def mergeTwoLists(self, list1: Optional[ListNode], list2: Optional[ListNode]) -> Optional[ListNode]:
        dummy = ListNode(0)
        current = dummy

        while list1 and list2:
            if list1.val <= list2.val:
                current.next = list1
                list1 = list1.next
            else:
                current.next = list2
                list2 = list2.next
            current = current.next

        current.next = list1 or list2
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
    l1 = create_list([1,2,4])
    l2 = create_list([1,3,4])
    result = to_list(s.mergeTwoLists(l1, l2))
    assert result == [1,1,2,3,4,4]
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
双指针，每次选较小的节点接到结果链表。

图示：

    l1: 1 → 2 → 4
    l2: 1 → 3 → 4

    ┌─────────────────────────────────────────┐
    │  比较 1 和 1 → 选 l1 的 1             │
    │  比较 2 和 1 → 选 l2 的 1             │
    │  比较 2 和 3 → 选 l1 的 2             │
    │  比较 4 和 3 → 选 l2 的 3             │
    │  比较 4 和 4 → 选 l1 的 4             │
    │  l2 剩余 4 → 接上                     │
    │                                          │
    │  结果: 1→1→2→3→4→4                     │
    └─────────────────────────────────────────┘

时间复杂度：O(m + n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
