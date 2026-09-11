/*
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
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* 开放寻址哈希表: key 存值, value 存该值在 data 中的下标 */
typedef struct {
    int key;
    int value;
    char state; /* 0 空, 1 使用, 2 墓碑(已删除) */
} Entry;

typedef struct {
    Entry *entries;
    int cap;
    int count;
} HashMap;

static unsigned hash(int key, int cap) {
    return ((unsigned)key * 2654435761u) % (unsigned)cap;
}

static void map_init(HashMap *m, int cap) {
    m->cap = cap;
    m->count = 0;
    m->entries = calloc((size_t)cap, sizeof(Entry));
}

static void map_free(HashMap *m) {
    free(m->entries);
}

/* 扩容并重建: 只搬 state==1 的条目, 墓碑被丢弃 */
static void map_resize(HashMap *m) {
    int oldcap = m->cap;
    Entry *old = m->entries;
    m->cap = m->cap * 2;
    m->entries = calloc((size_t)m->cap, sizeof(Entry));
    m->count = 0;
    for (int i = 0; i < oldcap; i++) {
        if (old[i].state == 1) {
            unsigned h = hash(old[i].key, m->cap);
            while (m->entries[h].state != 0) h = (h + 1) % (unsigned)m->cap;
            m->entries[h] = old[i];
            m->count++;
        }
    }
    free(old);
}

/* 返回 value(下标), 不存在返回 -1 */
static int map_get(HashMap *m, int key) {
    unsigned h = hash(key, m->cap);
    while (m->entries[h].state != 0) {
        if (m->entries[h].state == 1 && m->entries[h].key == key)
            return m->entries[h].value;
        h = (h + 1) % (unsigned)m->cap;
    }
    return -1;
}

static void map_set(HashMap *m, int key, int value) {
    if ((m->count + 1) * 10 >= m->cap * 7) map_resize(m); /* 负载因子 ~0.7 */
    unsigned h = hash(key, m->cap);
    int first_tomb = -1;
    while (m->entries[h].state != 0) {
        if (m->entries[h].state == 1 && m->entries[h].key == key) {
            m->entries[h].value = value;
            return;
        }
        if (first_tomb < 0 && m->entries[h].state == 2) first_tomb = (int)h;
        h = (h + 1) % (unsigned)m->cap;
    }
    int slot = (first_tomb >= 0) ? first_tomb : (int)h;
    m->entries[slot].key = key;
    m->entries[slot].value = value;
    m->entries[slot].state = 1;
    m->count++;
}

static void map_remove(HashMap *m, int key) {
    unsigned h = hash(key, m->cap);
    while (m->entries[h].state != 0) {
        if (m->entries[h].state == 1 && m->entries[h].key == key) {
            m->entries[h].state = 2; /* 标记墓碑, 不打断探测链 */
            m->count--;
            return;
        }
        h = (h + 1) % (unsigned)m->cap;
    }
}

typedef struct {
    int *data;
    int size;
    int cap;
    HashMap idx; /* val -> data 下标 */
} RandomizedSet;

RandomizedSet* randomizedSetCreate() {
    RandomizedSet *rs = malloc(sizeof(*rs));
    rs->data = malloc(16 * sizeof(int));
    rs->size = 0;
    rs->cap = 16;
    map_init(&rs->idx, 32);
    return rs;
}

bool randomizedSetInsert(RandomizedSet* obj, int val) {
    if (map_get(&obj->idx, val) != -1) return false;
    if (obj->size == obj->cap) {
        obj->cap *= 2;
        obj->data = realloc(obj->data, (size_t)obj->cap * sizeof(int));
    }
    map_set(&obj->idx, val, obj->size);
    obj->data[obj->size++] = val;
    return true;
}

bool randomizedSetRemove(RandomizedSet* obj, int val) {
    int i = map_get(&obj->idx, val);
    if (i == -1) return false;
    int last = obj->data[obj->size - 1];
    obj->data[i] = last;
    map_set(&obj->idx, last, i);
    obj->size--;
    map_remove(&obj->idx, val);
    return true;
}

int randomizedSetGetRandom(RandomizedSet* obj) {
    return obj->data[rand() % obj->size];
}

void randomizedSetFree(RandomizedSet* obj) {
    free(obj->data);
    map_free(&obj->idx);
    free(obj);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 覆盖删除后继续插入/查询的场景, 验证墓碑哈希表正确性 */
    RandomizedSet *rs = randomizedSetCreate();

    CHECK(randomizedSetInsert(rs, 1) == true);
    printf("✓ 测试1通过: insert(1) -> True\n");

    CHECK(randomizedSetRemove(rs, 2) == false);
    printf("✓ 测试2通过: remove(2) -> False（不存在）\n");

    CHECK(randomizedSetInsert(rs, 2) == true);
    printf("✓ 测试3通过: insert(2) -> True\n");

    int v = randomizedSetGetRandom(rs);
    CHECK(v == 1 || v == 2);
    printf("✓ 测试4通过: getRandom() -> %d（属于集合）\n", v);

    CHECK(randomizedSetRemove(rs, 1) == true);
    printf("✓ 测试5通过: remove(1) -> True\n");

    CHECK(randomizedSetInsert(rs, 2) == false);
    printf("✓ 测试6通过: insert(2) -> False（已存在）\n");

    CHECK(randomizedSetGetRandom(rs) == 2);
    printf("✓ 测试7通过: getRandom() -> 2（集合中唯一元素）\n");

    /* 压力: 大量插入/删除后哈希表仍正确 */
    for (int i = 0; i < 100; i++) randomizedSetInsert(rs, i + 10);
    for (int i = 0; i < 100; i++) CHECK(randomizedSetRemove(rs, i + 10) == true);
    CHECK(randomizedSetRemove(rs, 2) == true);
    CHECK(randomizedSetRemove(rs, 2) == false);
    randomizedSetFree(rs);
    printf("✓ 测试8通过: 压力测试删除后状态一致\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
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
*/