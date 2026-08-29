"""
LeetCode 138. 复制带随机指针的链表 (Copy List with Random Pointer)

题目描述：
给你一个长度为 n 的链表，每个节点包含一个额外的随机指针 random。
该指针可以指向链表中的任何节点或空节点。构造这个链表的深拷贝。

示例：
输入：head = [[7,null],[13,0],[11,4],[10,2],[1,0]]
输出：[[7,null],[13,0],[11,4],[10,2],[1,0]]
"""

from typing import Optional, List


class Node:
    def __init__(self, val=0, next=None, random=None):
        self.val = val
        self.next = next
        self.random = random


class Solution:
    def copyRandomList(self, head: 'Optional[Node]') -> 'Optional[Node]':
        if not head:
            return None

        mapping = {}
        current = head
        while current:
            mapping[current] = Node(current.val)
            current = current.next

        current = head
        while current:
            if current.next:
                mapping[current].next = mapping[current.next]
            if current.random:
                mapping[current].random = mapping[current.random]
            current = current.next

        return mapping[head]


def create_list(arr: List[List[int]]) -> Optional[Node]:
    if not arr:
        return None
    nodes = [Node(val) for val, _ in arr]
    for i, (_, random_idx) in enumerate(arr):
        if i + 1 < len(arr):
            nodes[i].next = nodes[i + 1]
        if random_idx is not None:
            nodes[i].random = nodes[random_idx]
    return nodes[0] if nodes else None


def to_list(head: Optional[Node]) -> List[List[int]]:
    result = []
    node_to_idx = {}
    current = head
    idx = 0
    while current:
        node_to_idx[current] = idx
        current = current.next
        idx += 1
    current = head
    while current:
        random_idx = node_to_idx.get(current.random) if current.random else None
        result.append([current.val, random_idx])
        current = current.next
    return result


def test():
    s = Solution()

    # 测试1
    head1 = create_list([[7,None],[13,0],[11,4],[10,2],[1,0]])
    result1 = to_list(s.copyRandomList(head1))
    assert result1 == [[7,None],[13,0],[11,4],[10,2],[1,0]]
    print("✓ 测试1通过")

    # 测试2
    head2 = create_list([[1,1],[2,1]])
    result2 = to_list(s.copyRandomList(head2))
    assert result2 == [[1,1],[2,1]]
    print("✓ 测试2通过")

    # 测试3
    head3 = create_list([[3,None],[3,0],[3,None]])
    result3 = to_list(s.copyRandomList(head3))
    assert result3 == [[3,None],[3,0],[3,None]]
    print("✓ 测试3通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
使用哈希表建立原节点到新节点的映射，然后连接新节点的 next 和 random。

图示：

    原链表: 7 → 13 → 11 → 10 → 1
            ↑    ↑    ↑    ↑    ↑
           None  0    4    2    0

    第1步：创建所有新节点
    ┌─────────────────────────────────────────┐
    │  原节点  →  新节点                      │
    │  7      →  7'                           │
    │  13     →  13'                          │
    │  11     →  11'                          │
    │  10     →  10'                          │
    │  1      →  1'                           │
    └─────────────────────────────────────────┘

    第2步：连接 next 和 random
    ┌─────────────────────────────────────────┐
    │  7'  →  13' → 11' → 10' → 1'          │
    │  ↑      ↑     ↑     ↑     ↑            │
    │  None   7'    11'   10'   7'           │
    │  (random)                                │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
