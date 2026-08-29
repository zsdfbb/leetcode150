"""
LeetCode 82. 删除排序链表中的重复元素 II (Remove Duplicates from Sorted List II)

题目描述：
给定一个已排序的链表的头 first，删除原始链表中所有重复数字的节点，
只留下原始链表中没有重复出现的数字。返回已排序的链表。

示例：
输入：head = [1,2,3,3,4,4,5]
输出：[1,2,5]
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def deleteDuplicates(self, head: Optional[ListNode]) -> Optional[ListNode]:
        dummy = ListNode(0, head)
        prev = dummy

        while prev.next:
            curr = prev.next
            if curr.next and curr.val == curr.next.val:
                while curr.next and curr.val == curr.next.val:
                    curr = curr.next
                prev.next = curr.next
            else:
                prev = prev.next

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

    head = create_list([1, 2, 3, 3, 4, 4, 5])
    result = to_list(s.deleteDuplicates(head))
    assert result == [1, 2, 5]
    print("✓ 测试1通过: [1,2,3,3,4,4,5] -> [1,2,5]")

    head = create_list([1, 1, 1, 2, 3])
    result = to_list(s.deleteDuplicates(head))
    assert result == [2, 3]
    print("✓ 测试2通过: [1,1,1,2,3] -> [2,3]")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

使用哑节点和前驱指针，当发现重复值时跳过所有重复节点。

图示：
1 → 2 → 3 → 3 → 4 → 4 → 5
dummy → 1 → 2 → 3 → 3 → 4 → 4 → 5
prev    curr
当 curr.val == curr.next.val 时，跳过所有相同值的节点
"""

if __name__ == "__main__":
    test()
