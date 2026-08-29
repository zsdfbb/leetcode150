"""
LeetCode 92. 反转链表 II (Reverse Linked List II)

题目描述：
给你单链表的头指针 head 和两个整数 left 和 right，其中 left <= right。
请你反转从位置 left 到位置 right 的链表节点，返回反转后的链表。

示例：
输入：head = [1,2,3,4,5], left = 2, right = 4
输出：[1,4,3,2,5]
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def reverseBetween(self, head: Optional[ListNode], left: int, right: int) -> Optional[ListNode]:
        if not head or left == right:
            return head

        dummy = ListNode(0, head)
        prev = dummy

        for _ in range(left - 1):
            prev = prev.next

        current = prev.next
        for _ in range(right - left):
            next_node = current.next
            current.next = next_node.next
            next_node.next = prev.next
            prev.next = next_node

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
    result = to_list(s.reverseBetween(head, 2, 4))
    assert result == [1, 4, 3, 2, 5]
    print("✓ 测试1通过: 反转位置2到4")

    # 测试2
    head = create_list([5])
    result = to_list(s.reverseBetween(head, 1, 1))
    assert result == [5]
    print("✓ 测试2通过: 单节点")

    # 测试3
    head = create_list([1, 2, 3])
    result = to_list(s.reverseBetween(head, 1, 3))
    assert result == [3, 2, 1]
    print("✓ 测试3通过: 反转全部")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
找到反转区间的前一个节点，然后逐个将节点插入到反转位置。

图示：

    head = 1 → 2 → 3 → 4 → 5, left=2, right=4

    ┌─────────────────────────────────────────┐
    │  prev 指向位置1: 1                      │
    │  current 指向位置2: 2                   │
    │                                          │
    │  反转过程（3次操作）：                   │
    │                                          │
    │  1→2→3→4→5 → 1→3→2→4→5                 │
    │  1→3→2→4→5 → 1→4→3→2→5                 │
    │                                          │
    │  结果: 1 → 4 → 3 → 2 → 5               │
    └─────────────────────────────────────────┘

    详细步骤：
    ┌─────────────────────────────────────────┐
    │  步骤1: 把3插到2前面                    │
    │  prev(1) → 3 → 2 → 4 → 5              │
    │                                          │
    │  步骤2: 把4插到3前面                    │
    │  prev(1) → 4 → 3 → 2 → 5              │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
