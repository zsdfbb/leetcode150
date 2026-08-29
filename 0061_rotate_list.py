"""
LeetCode 61. 旋转链表 (Rotate List)

题目描述：
给你一个链表的头节点 head，旋转链表，将链表每个节点向右移动 k 个位置。

示例：
输入：head = [1,2,3,4,5], k = 2
输出：[4,5,1,2,3]
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def rotateRight(self, head: Optional[ListNode], k: int) -> Optional[ListNode]:
        if not head or not head.next or k == 0:
            return head

        # 计算长度并找到尾节点
        length = 1
        tail = head
        while tail.next:
            tail = tail.next
            length += 1

        k %= length
        if k == 0:
            return head

        # 找到新的尾节点
        new_tail = head
        for _ in range(length - k - 1):
            new_tail = new_tail.next

        new_head = new_tail.next
        new_tail.next = None
        tail.next = head

        return new_head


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
    result = to_list(s.rotateRight(head, 2))
    assert result == [4, 5, 1, 2, 3]
    print("✓ 测试1通过: [1,2,3,4,5], k=2")

    # 测试2
    head = create_list([0, 1, 2])
    result = to_list(s.rotateRight(head, 4))
    assert result == [2, 0, 1]
    print("✓ 测试2通过: [0,1,2], k=4")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
成环后断开。先连成环，再找新的断开位置。

图示：

    head = 1 → 2 → 3 → 4 → 5, k = 2

    ┌─────────────────────────────────────────┐
    │  第1步：连成环                          │
    │  1 → 2 → 3 → 4 → 5 → 1 (环)          │
    │                                          │
    │  第2步：找新尾节点                       │
    │  length = 5, k = 2                      │
    │  新尾在位置 5-2-1 = 2 (节点3)          │
    │                                          │
    │  第3步：断开                            │
    │  1 → 2 → 3 → 4 → 5                     │
    │              ↑     ↓                     │
    │              └─────┘ (新头=4)           │
    │                                          │
    │  结果: 4 → 5 → 1 → 2 → 3               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
