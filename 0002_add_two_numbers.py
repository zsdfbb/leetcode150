"""
LeetCode 2. 两数相加 (Add Two Numbers)

题目描述：
给你两个非空链表，表示两个非负整数。它们每位数字都是按逆序存储的，
并且每个节点只能存储一位数字。请你将两个数相加，并以相同形式返回一个表示和的链表。

示例：
输入：l1 = [2,4,3], l2 = [5,6,4]
输出：[7,0,8]
解释：342 + 465 = 807
"""

from typing import Optional, List


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    def addTwoNumbers(self, l1: Optional[ListNode], l2: Optional[ListNode]) -> Optional[ListNode]:
        dummy = ListNode(0)
        current = dummy
        carry = 0

        while l1 or l2 or carry:
            val1 = l1.val if l1 else 0
            val2 = l2.val if l2 else 0

            total = val1 + val2 + carry
            carry = total // 10
            current.next = ListNode(total % 10)

            current = current.next
            l1 = l1.next if l1 else None
            l2 = l2.next if l2 else None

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

    # 测试1：基本用例
    l1 = create_list([2, 4, 3])
    l2 = create_list([5, 6, 4])
    result = to_list(s.addTwoNumbers(l1, l2))
    assert result == [7, 0, 8], f"测试1失败: {result}"
    print(f"✓ 测试1通过: [2,4,3] + [5,6,4] = {result}")

    # 测试2：有进位
    l1 = create_list([9, 9, 9])
    l2 = create_list([1])
    result = to_list(s.addTwoNumbers(l1, l2))
    assert result == [0, 0, 0, 1], f"测试2失败: {result}"
    print(f"✓ 测试2通过: [9,9,9] + [1] = {result}")

    # 测试3：不同长度
    l1 = create_list([9, 9, 9, 9, 9, 9, 9])
    l2 = create_list([9, 9, 9, 9])
    result = to_list(s.addTwoNumbers(l1, l2))
    assert result == [8, 9, 9, 9, 0, 0, 0, 1], f"测试3失败: {result}"
    print(f"✓ 测试3通过: [9,9,9,9,9,9,9] + [9,9,9,9] = {result}")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
模拟加法运算，从最低位开始逐位相加，处理进位。

图示：

    l1:    2 → 4 → 3    (表示 342)
    l2:    5 → 6 → 4    (表示 465)
    
    计算过程：
    ┌──────────────────────────────────────┐
    │  个位: 2 + 5 + 0(进位) = 7          │
    │  写入 7，进位 0                       │
    │                                      │
    │  十位: 4 + 6 + 0(进位) = 10         │
    │  写入 0，进位 1                       │
    │                                      │
    │  百位: 3 + 4 + 1(进位) = 8          │
    │  写入 8，进位 0                       │
    └──────────────────────────────────────┘
    
    结果: 7 → 0 → 8    (表示 807)

算法步骤：
1. 创建哑节点（方便处理头节点）
2. 同时遍历两个链表
3. 对于每一对节点，计算 sum = val1 + val2 + carry
4. carry = sum // 10（进位）
5. 新节点的值 = sum % 10
6. 继续下一个节点，直到两个链表都为空且没有进位

边界情况：
- 两个链表长度不同
- 最后有进位
- 一个链表为空

时间复杂度：O(max(m, n))，m 和 n 是两个链表的长度
空间复杂度：O(max(m, n))，结果链表的长度
"""

if __name__ == "__main__":
    test()
