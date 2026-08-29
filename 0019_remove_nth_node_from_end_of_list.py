"""
LeetCode 19. 删除链表的倒数第 N 个结点 (Remove Nth Node From End of List)

题目描述：
给你一个链表，删除链表的倒数第 n 个结点，并且返回链表的头结点。

示例：
输入：head = [1,2,3,4,5], n = 2
输出：[1,2,3,5]
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def removeNthFromEnd(self, head: Optional[ListNode], n: int) -> Optional[ListNode]:
        dummy = ListNode(0, head)
        slow = fast = dummy

        for _ in range(n + 1):
            fast = fast.next

        while fast:
            slow = slow.next
            fast = fast.next

        slow.next = slow.next.next
        return dummy.next


def create_list(arr: List[int]) -> Optional[ListNode]:
    dummy = ListNode(0)
    current = dummy
    for val in arr:
        current.next = ListNode(val)
        current = current.next
    return dummy.next


def to_list(head: Optional[ListNode]) -> List[int]:
    result = []
    while head:
        result.append(head.val)
        head = head.next
    return result


def test():
    s = Solution()

    # 测试1
    head = create_list([1, 2, 3, 4, 5])
    result = to_list(s.removeNthFromEnd(head, 2))
    assert result == [1, 2, 3, 5]
    print("✓ 测试1通过: 删除倒数第2个")

    # 测试2
    head = create_list([1])
    result = to_list(s.removeNthFromEnd(head, 1))
    assert result == []
    print("✓ 测试2通过: 删除唯一节点")

    # 测试3
    head = create_list([1, 2])
    result = to_list(s.removeNthFromEnd(head, 1))
    assert result == [1]
    print("✓ 测试3通过: 删除倒数第1个")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
双指针。快指针先走 n+1 步，然后一起走，快指针到末尾时慢指针在要删除节点的前一个。

图示：

    head = 1 → 2 → 3 → 4 → 5, n = 2

    ┌─────────────────────────────────────────┐
    │  初始: slow=dummy, fast=dummy           │
    │  fast 先走 n+1=3 步                     │
    │                                          │
    │  slow: dummy(0)                         │
    │  fast: 3                                │
    │                                          │
    │  一起走直到 fast=None                   │
    │  slow: 3 (要删除节点的前一个)           │
    │  fast: None                              │
    │                                          │
    │  slow.next = slow.next.next             │
    │  删除节点 4                              │
    │  结果: 1 → 2 → 3 → 5                   │
    └─────────────────────────────────────────┘

为什么快指针先走 n+1 步？
- 这样当 fast 到末尾时，slow 恰好在要删除节点的前一个位置
- 方便直接删除

时间复杂度：O(L)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
