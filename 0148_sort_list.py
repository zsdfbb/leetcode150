"""
LeetCode 148. 排序链表 (Sort List)

题目描述：
给你链表的头结点 head，请将其按升序排列并返回排序后的链表。要求 O(n log n) 时间复杂度。

示例：
输入：head = [4,2,1,3]
输出：[1,2,3,4]
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def sortList(self, head: Optional[ListNode]) -> Optional[ListNode]:
        if not head or not head.next:
            return head

        slow, fast = head, head.next
        while fast and fast.next:
            slow = slow.next
            fast = fast.next.next

        mid = slow.next
        slow.next = None

        left = self.sortList(head)
        right = self.sortList(mid)

        dummy = ListNode(0)
        curr = dummy
        while left and right:
            if left.val <= right.val:
                curr.next = left
                left = left.next
            else:
                curr.next = right
                right = right.next
            curr = curr.next
        curr.next = left or right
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
    head = create_list([4, 2, 1, 3])
    result = to_list(s.sortList(head))
    assert result == [1, 2, 3, 4]
    print("✓ 测试通过!")


"""
===== 思路讲解 =====

归并排序：找中点，递归排序左右，合并两个有序链表。
"""

if __name__ == "__main__":
    test()
