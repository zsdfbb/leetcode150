/*
LeetCode 146. LRU 缓存 (LRU Cache)

题目描述：
请你设计并实现一个满足 LRU (最近最少使用) 缓存约束的数据结构。
实现 LRUCache 类：get 和 put 操作。

示例：
输入：["LRUCache","put","put","get","put","get"]
     [[2],[1,1],[2,2],[1],[3,3],[2]]
输出：[null,null,null,1,null,-1]
*/
#include <stdio.h>
#include <stdlib.h>

#define CAP 10000

/* 简化实现：cap 内数组 + 线性扫描 + 访问时间戳维护 LRU 顺序 */
typedef struct {
    int cap;
    int size;
    unsigned long long tick; /* 单调递增的访问时间戳 */
    int keys[CAP];
    int vals[CAP];
    unsigned long long stamp[CAP];
} LRUCache;

LRUCache* lRUCacheCreate(int capacity) {
    LRUCache *c = calloc(1, sizeof(LRUCache));
    c->cap = capacity;
    c->size = 0;
    c->tick = 0;
    return c;
}

int lRUCacheGet(LRUCache *obj, int key) {
    for (int i = 0; i < obj->size; i++) {
        if (obj->keys[i] == key) {
            obj->stamp[i] = ++obj->tick;
            return obj->vals[i];
        }
    }
    return -1;
}

void lRUCachePut(LRUCache *obj, int key, int value) {
    for (int i = 0; i < obj->size; i++) {
        if (obj->keys[i] == key) {
            obj->vals[i] = value;
            obj->stamp[i] = ++obj->tick;
            return;
        }
    }
    if (obj->size < obj->cap) {
        int i = obj->size++;
        obj->keys[i] = key;
        obj->vals[i] = value;
        obj->stamp[i] = ++obj->tick;
        return;
    }
    /* 容量已满：驱逐时间戳最小的槽位 (LRU) */
    int lru = 0;
    for (int i = 1; i < obj->size; i++) {
        if (obj->stamp[i] < obj->stamp[lru]) lru = i;
    }
    obj->keys[lru] = key;
    obj->vals[lru] = value;
    obj->stamp[lru] = ++obj->tick;
}

void lRUCacheFree(LRUCache *obj) {
    free(obj);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    LRUCache *lru = lRUCacheCreate(2);

    lRUCachePut(lru, 1, 1);
    lRUCachePut(lru, 2, 2);
    CHECK(lRUCacheGet(lru, 1) == 1);
    printf("✓ 测试1通过: get(1) == 1\n");

    lRUCachePut(lru, 3, 3);
    CHECK(lRUCacheGet(lru, 2) == -1);
    printf("✓ 测试2通过: put(3,3) 后 get(2) == -1\n");

    lRUCacheFree(lru);
    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
OrderedDict 维护插入顺序，move_to_end 实现 O(1) 的访问更新。
(本 C 简化实现用"数组 + 线性扫描 + 时间戳"模拟 LRU 剔除。)

图示：

    ┌─────────────────────────────────────────┐
    │  put(1,1): 缓存 [1]                    │
    │  put(2,2): 缓存 [1, 2]                 │
    │  get(1): 访问1, 缓存 [2, 1]           │
    │  put(3,3): 超容量, 删除2, 缓存 [1, 3] │
    │  get(2): 返回 -1 (已删除)              │
    └─────────────────────────────────────────┘

时间复杂度：O(capacity)（哈希版本为 O(1)）
空间复杂度：O(capacity)
*/