"""
LeetCode 141. 环形链表 (Linked List Cycle)

题目描述：
给你一个链表的头节点 head，判断链表中是否有环。
如果链表中存在环，则返回 true；否则返回 false。

示例：
输入：head = [3,2,0,-4], pos = 1
输出：true
"""

from typing import Optional


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def hasCycle(self, head: Optional[ListNode]) -> bool:
        slow = fast = head

        while fast and fast.next:
            slow = slow.next
            fast = fast.next.next
            if slow == fast:
                return True

        return False


def test():
    s = Solution()
    head = ListNode(3)
    head.next = ListNode(2)
    head.next.next = ListNode(0)
    head.next.next.next = ListNode(-4)
    head.next.next.next.next = head.next
    assert s.hasCycle(head) == True
    print("✓ 测试1通过")

    head = ListNode(1)
    assert s.hasCycle(head) == False
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
快慢指针。如果有环，快指针终将追上慢指针。

图示：

    3 → 2 → 0 → -4
        ↑         │
        └─────────┘

    ┌─────────────────────────────────────────┐
    │  slow: 3 → 2 → 0 → -4 → 2 → ...      │
    │  fast: 3 → 0 → 2 → -4 → 0 → ...      │
    │                                          │
    │  在节点2相遇 → 有环                    │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
