"""
LeetCode 25. K 个一组翻转链表 (Reverse Nodes in k-Group)

题目描述：
给你链表的头节点 head，每 k 个节点一组进行翻转，请你返回修改后的链表。
k 是正整数，且小于或等于链表的长度。如果节点总数不是 k 的整数倍，
那么请将最后剩余的节点保持原有顺序。

示例：
输入：head = [1,2,3,4,5], k = 2
输出：[2,1,4,3,5]
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def reverseKGroup(self, head: Optional[ListNode], k: int) -> Optional[ListNode]:
        def reverse(start: ListNode, end: ListNode) -> ListNode:
            prev = None
            current = start
            while current != end:
                next_node = current.next
                current.next = prev
                prev = current
                current = next_node
            return prev

        dummy = ListNode(0, head)
        prev_group = dummy

        while True:
            # 检查剩余节点是否够 k 个
            check = prev_group
            for _ in range(k):
                check = check.next
                if not check:
                    return dummy.next

            # 翻转这一组
            group_start = prev_group.next
            group_end = check.next

            reversed_head = reverse(group_start, group_end)

            prev_group.next = reversed_head
            group_start.next = group_end
            prev_group = group_start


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
    result = to_list(s.reverseKGroup(head, 2))
    assert result == [2, 1, 4, 3, 5]
    print("✓ 测试1通过: k=2")

    # 测试2
    head = create_list([1, 2, 3, 4, 5])
    result = to_list(s.reverseKGroup(head, 3))
    assert result == [3, 2, 1, 4, 5]
    print("✓ 测试2通过: k=3")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
分组翻转。每 k 个一组，翻转后连接，剩余不足 k 个保持原样。

图示：

    head = 1 → 2 → 3 → 4 → 5, k = 2

    ┌─────────────────────────────────────────┐
    │  第1组: [1, 2] → 翻转 → [2, 1]         │
    │  第2组: [3, 4] → 翻转 → [4, 3]         │
    │  剩余: [5] → 保持                       │
    │                                          │
    │  结果: 2 → 1 → 4 → 3 → 5               │
    └─────────────────────────────────────────┘

    k = 3
    ┌─────────────────────────────────────────┐
    │  第1组: [1, 2, 3] → 翻转 → [3, 2, 1]  │
    │  剩余: [4, 5] → 保持（不足k个）        │
    │                                          │
    │  结果: 3 → 2 → 1 → 4 → 5               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
