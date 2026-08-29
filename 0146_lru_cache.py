"""
LeetCode 146. LRU 缓存 (LRU Cache)

题目描述：
请你设计并实现一个满足 LRU (最近最少使用) 缓存约束的数据结构。
实现 LRUCache 类：get 和 put 操作。

示例：
输入：["LRUCache","put","put","get","put","get"]
     [[2],[1,1],[2,2],[1],[3,3],[2]]
输出：[null,null,null,1,null,-1]
"""

from collections import OrderedDict


class LRUCache:
    def __init__(self, capacity: int):
        self.cache = OrderedDict()
        self.capacity = capacity

    def get(self, key: int) -> int:
        if key not in self.cache:
            return -1
        self.cache.move_to_end(key)
        return self.cache[key]

    def put(self, key: int, value: int) -> None:
        if key in self.cache:
            self.cache.move_to_end(key)
        self.cache[key] = value
        if len(self.cache) > self.capacity:
            self.cache.popitem(last=False)


def test():
    lru = LRUCache(2)
    lru.put(1, 1)
    lru.put(2, 2)
    assert lru.get(1) == 1
    lru.put(3, 3)
    assert lru.get(2) == -1
    print("✓ 测试通过")


"""
===== 思路讲解 =====

核心思想：
OrderedDict 维护插入顺序，move_to_end 实现 O(1) 的访问更新。

图示：

    ┌─────────────────────────────────────────┐
    │  put(1,1): 缓存 [1]                    │
    │  put(2,2): 缓存 [1, 2]                 │
    │  get(1): 访问1, 缓存 [2, 1]           │
    │  put(3,3): 超容量, 删除2, 缓存 [1, 3] │
    │  get(2): 返回 -1 (已删除)              │
    └─────────────────────────────────────────┘

时间复杂度：O(1)
空间复杂度：O(capacity)
"""

if __name__ == "__main__":
    test()
