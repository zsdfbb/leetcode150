"""
LeetCode 142. 环形链表 II (Linked List Cycle II)

题目描述：
给定一个链表的头节点 head，返回链表开始入环的第一个节点。如果链表无环，则返回 null。

示例：
输入：head = [3,2,0,-4], pos = 1
输出：tail connects to node index 1
"""

from typing import Optional


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def detectCycle(self, head: Optional[ListNode]) -> Optional[ListNode]:
        slow = fast = head

        while fast and fast.next:
            slow = slow.next
            fast = fast.next.next
            if slow == fast:
                slow = head
                while slow != fast:
                    slow = slow.next
                    fast = fast.next
                return slow

        return None


def test():
    s = Solution()
    head = ListNode(3)
    node2 = ListNode(2)
    node0 = ListNode(0)
    node4 = ListNode(-4)
    head.next = node2
    node2.next = node0
    node0.next = node4
    node4.next = node2
    assert s.detectCycle(head) == node2
    print("✓ 测试1通过")

    head = ListNode(1)
    assert s.detectCycle(head) == None
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
Floyd判圈。找到相遇点后，让一个指针从头开始，一个从相遇点开始，再次相遇就是环入口。

图示：

    3 → 2 → 0 → -4
        ↑         │
        └─────────┘

    ┌─────────────────────────────────────────┐
    │  第1阶段: 找相遇点                     │
    │  slow: 3→2→0→-4→2                     │
    │  fast: 3→0→2→-4→0→2                   │
    │  在节点2相遇                            │
    │                                          │
    │  第2阶段: 找环入口                     │
    │  slow从head: 3→2                       │
    │  fast从相遇点: 2                       │
    │  在节点2相遇 → 环入口                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
