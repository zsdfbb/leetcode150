"""
LeetCode 86. 分隔链表 (Partition List)

题目描述：
给你一个链表的头节点 head 和一个特定值 x，请你对链表进行分隔，
使得所有小于 x 的节点都出现在大于或等于 x 的节点之前。
你应当保留两个分区中每个节点的初始相对位置。

示例：
输入：head = [1,4,3,2,5,2], x = 3
输出：[1,2,2,4,3,5]
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def partition(self, head: Optional[ListNode], x: int) -> Optional[ListNode]:
        small_dummy = ListNode(0)
        large_dummy = ListNode(0)
        small = small_dummy
        large = large_dummy

        while head:
            if head.val < x:
                small.next = head
                small = small.next
            else:
                large.next = head
                large = large.next
            head = head.next

        large.next = None
        small.next = large_dummy.next
        return small_dummy.next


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
    head = create_list([1, 4, 3, 2, 5, 2])
    result = to_list(s.partition(head, 3))
    assert result == [1, 2, 2, 4, 3, 5]
    print("✓ 测试1通过: [1,4,3,2,5,2], x=3")

    # 测试2
    head = create_list([2, 1])
    result = to_list(s.partition(head, 2))
    assert result == [1, 2]
    print("✓ 测试2通过: [2,1], x=2")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
创建两个链表：一个存小于 x 的节点，一个存大于等于 x 的节点，最后拼接。

图示：

    head = 1 → 4 → 3 → 2 → 5 → 2, x = 3

    ┌─────────────────────────────────────────┐
    │  small: 1 → 2 → 2                       │
    │  large: 4 → 3 → 5                       │
    │                                          │
    │  连接: 1 → 2 → 2 → 4 → 3 → 5           │
    └─────────────────────────────────────────┘

    遍历过程：
    ┌─────────────────────────────────────────┐
    │  1 < 3 → small: 1                       │
    │  4 >= 3 → large: 4                      │
    │  3 >= 3 → large: 4 → 3                  │
    │  2 < 3 → small: 1 → 2                   │
    │  5 >= 3 → large: 4 → 3 → 5              │
    │  2 < 3 → small: 1 → 2 → 2               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
