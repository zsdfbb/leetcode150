"""
LeetCode 160. 相交链表 (Intersection of Two Linked Lists)

题目描述：
给你两个单链表的头节点 headA 和 headB，请你找出并返回两个单链表相交的起始节点。如果不存在相交节点，返回 null。

示例：
输入：intersectVal = 8, listA = [4,1,8,4,5], listB = [5,6,1,8,4,5]
输出：Intersected at '8'
"""

from typing import Optional


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def getIntersectionNode(self, headA: ListNode, headB: ListNode) -> Optional[ListNode]:
        a, b = headA, headB

        while a != b:
            a = a.next if a else headB
            b = b.next if b else headA

        return a


def test():
    s = Solution()

    common = ListNode(8, ListNode(4, ListNode(5)))
    headA = ListNode(4, ListNode(1, common))
    headB = ListNode(5, ListNode(6, ListNode(1, common)))

    assert s.getIntersectionNode(headA, headB) == common
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
双指针。两个指针分别遍历两个链表，到末尾后切换到另一个链表头，相遇点即为交点。

图示：

    A: 4 → 1 → 8 → 4 → 5
    B: 5 → 6 → 1 → 8 → 4 → 5

    ┌─────────────────────────────────────────┐
    │  a: 4→1→8→4→5→null→5→6→1→8            │
    │  b: 5→6→1→8→4→5→null→4→1→8            │
    │                                          │
    │  在节点 8 相遇                          │
    │                                          │
    │  为什么有效？                           │
    │  a 走的距离 = A + 交点 + B尾部         │
    │  b 走的距离 = B + 交点 + A尾部         │
    │  距离相同，所以一定相遇                 │
    └─────────────────────────────────────────┘

时间复杂度：O(m + n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
