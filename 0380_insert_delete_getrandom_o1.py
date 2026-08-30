"""
LeetCode 380. O(1) 时间插入、删除和获取随机元素 (Insert Delete GetRandom O(1))

题目描述：
实现 RandomizedSet 类：
- RandomizedSet() 初始化 RandomizedSet 对象。
- bool insert(int val) 当元素 val 不存在时，向集合中插入该项，并返回 true；
  否则，返回 false。
- bool remove(int val) 当元素 val 存在时，从集合中移除该项，并返回 true；
  否则，返回 false。
- int getRandom() 随机返回现有集合中的一项（调用此方法时集合至少存在一个元素）。
  每个元素被返回的概率应该与其在集合中的权重严格一致。

示例：
输入：
["RandomizedSet", "insert", "remove", "insert", "getRandom", "remove", "insert", "getRandom"]
[[], [1], [2], [2], [], [1], [2], []]
输出：[null, true, false, false, 1, true, false, 2]
"""

from typing import List
import random


class RandomizedSet:

    def __init__(self):
        # list 存储所有值，用于 O(1) 按下标取随机数
        self.data: List[int] = []
        # val -> 在 data 中的索引，用于 O(1) 定位和删除
        self.idx: dict = {}

    def insert(self, val: int) -> bool:
        # 已存在则返回 False
        if val in self.idx:
            return False
        # 追加到末尾，记录其下标
        self.idx[val] = len(self.data)
        self.data.append(val)
        return True

    def remove(self, val: int) -> bool:
        # 不存在则返回 False
        if val not in self.idx:
            return False
        # 待删除元素的下标与列表末尾元素下标
        i = self.idx[val]
        last = self.data[-1]
        # 把末尾元素挪到待删除位置（O(1)），维护 idx 映射
        self.data[i] = last
        self.idx[last] = i
        # 弹出末尾，删除 val 的映射
        self.data.pop()
        del self.idx[val]
        return True

    def getRandom(self) -> int:
        # 等概率选取一个下标
        return random.choice(self.data)


def test():
    rs = RandomizedSet()
    assert rs.insert(1) is True
    print("✓ 测试1通过: insert(1) -> True")
    assert rs.remove(2) is False
    print("✓ 测试2通过: remove(2) -> False（不存在）")
    assert rs.insert(2) is True
    print("✓ 测试3通过: insert(2) -> True")
    # getRandom 应当在 {1, 2} 中
    v = rs.getRandom()
    assert v in (1, 2)
    print(f"✓ 测试4通过: getRandom() -> {v}（属于集合）")
    assert rs.remove(1) is True
    print("✓ 测试5通过: remove(1) -> True")
    assert rs.insert(2) is False
    print("✓ 测试6通过: insert(2) -> False（已存在）")
    # 验证删除后仍能正确随机
    assert rs.getRandom() == 2
    print("✓ 测试7通过: getRandom() -> 2（集合中唯一元素）")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
哈希表 + 列表。哈希表 val -> idx 提供 O(1) 的查找/定位，列表 data 提供 O(1)
的随机访问。删除时不是真的把元素从列表中移走（那样是 O(n)），而是把待删
元素与末尾元素交换，再 pop 末尾，这样删除也是 O(1)。

图示：

    假设当前 data = [10, 30, 20, 40], idx = {10:0, 30:1, 20:2, 40:3}
    现在要 remove(30)：

    ┌─────────────────────────────────────────┐
    │  步骤 1: 找到 30 的下标 i = 1          │
    │                                          │
    │  data:  [10, 30, 20, 40]                │
    │              ↑               ↑           │
    │             i=1             last=40      │
    │                                          │
    │  步骤 2: 把 last 挪到 i 处              │
    │                                          │
    │  data:  [10, 40, 20, 40]                │
    │              ↑               ↑           │
    │             i=1             待 pop       │
    │                                          │
    │  步骤 3: 更新 idx[40] = 1              │
    │                                          │
    │  idx = {10:0, 40:1, 20:2}              │
    │                                          │
    │  步骤 4: pop 末尾 + 删除 idx[30]        │
    │                                          │
    │  data:  [10, 40, 20]                    │
    │  idx  = {10:0, 40:1, 20:2}             │
    └─────────────────────────────────────────┘

    三种操作复杂度：

    ┌─────────────────────────────────────────┐
    │  insert(val)  : idx 查重 + append       │
    │                : O(1)                    │
    │                                          │
    │  remove(val)  : idx 定位 + 交换 + pop   │
    │                : O(1)                    │
    │                                          │
    │  getRandom()  : 随机选 data 下标        │
    │                : O(1)                    │
    └─────────────────────────────────────────┘

时间复杂度：insert / remove / getRandom 均为 O(1)
空间复杂度：O(n) — 哈希表与列表各存一份
"""

if __name__ == "__main__":
    test()
