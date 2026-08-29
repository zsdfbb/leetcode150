"""
LeetCode 206. 反转链表 (Reverse Linked List)

题目描述：
给你单链表的头节点 head，请你反转链表，并返回反转后的链表。

示例：
输入：head = [1,2,3,4,5]
输出：[5,4,3,2,1]
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def reverseList(self, head: Optional[ListNode]) -> Optional[ListNode]:
        prev = None
        current = head

        while current:
            next_node = current.next
            current.next = prev
            prev = current
            current = next_node

        return prev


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
    result = to_list(s.reverseList(head))
    assert result == [5, 4, 3, 2, 1]
    print("✓ 测试1通过: [1,2,3,4,5] -> [5,4,3,2,1]")

    # 测试2
    head = create_list([1, 2])
    result = to_list(s.reverseList(head))
    assert result == [2, 1]
    print("✓ 测试2通过: [1,2] -> [2,1]")

    # 测试3
    assert s.reverseList(None) is None
    print("✓ 测试3通过: None -> None")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
逐个反转指针方向。维护 prev、current、next 三个指针。

图示：

    head = 1 → 2 → 3 → 4 → 5

    ┌─────────────────────────────────────────┐
    │  初始: prev=None, current=1            │
    │                                          │
    │  步骤1:                                 │
    │  next = 2                               │
    │  1 → None                               │
    │  prev=1, current=2                      │
    │                                          │
    │  步骤2:                                 │
    │  next = 3                               │
    │  2 → 1 → None                           │
    │  prev=2, current=3                      │
    │                                          │
    │  步骤3:                                 │
    │  next = 4                               │
    │  3 → 2 → 1 → None                       │
    │  prev=3, current=4                      │
    │                                          │
    │  步骤4:                                 │
    │  next = 5                               │
    │  4 → 3 → 2 → 1 → None                   │
    │  prev=4, current=5                      │
    │                                          │
    │  步骤5:                                 │
    │  next = None                            │
    │  5 → 4 → 3 → 2 → 1 → None               │
    │  prev=5, current=None                   │
    │                                          │
    │  返回 prev=5                            │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
