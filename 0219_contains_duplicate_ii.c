/*
LeetCode 219. 存在重复元素 II (Contains Duplicate II)

题目描述：
给你一个整数数组 nums 和一个整数 k，判断数组中是否存在两个不同的索引 i 和 j，
使得 nums[i] == nums[j]，并且 abs(i - j) <= k。

示例：
输入：nums = [1,2,3,1], k = 3
输出：true
*/
#include <stdio.h>
#include <stdlib.h>

/* 开放寻址哈希表: key 存数字, value 存最近出现的下标 */
typedef struct {
    int key;
    int value;
    int used;
} Entry;

typedef struct {
    Entry *entries;
    int cap;
} HashMap;

static unsigned hash(int key, int cap) {
    return ((unsigned)key * 2654435761u) % (unsigned)cap;
}

static void map_init(HashMap *m, int cap) {
    m->cap = cap;
    m->entries = calloc((size_t)cap, sizeof(Entry));
}

static void map_free(HashMap *m) {
    free(m->entries);
}

static void map_set(HashMap *m, int key, int value) {
    unsigned h = hash(key, m->cap);
    /* 若 key 已存在则原位更新为最新下标 */
    while (m->entries[h].used) {
        if (m->entries[h].key == key) {
            m->entries[h].value = value;
            return;
        }
        h = (h + 1) % (unsigned)m->cap;
    }
    m->entries[h].key = key;
    m->entries[h].value = value;
    m->entries[h].used = 1;
}

static int map_get(HashMap *m, int key, int *out) {
    unsigned h = hash(key, m->cap);
    while (m->entries[h].used) {
        if (m->entries[h].key == key) {
            *out = m->entries[h].value;
            return 1;
        }
        h = (h + 1) % (unsigned)m->cap;
    }
    return 0;
}

int containsNearbyDuplicate(int* nums, int numsSize, int k) {
    HashMap m;
    map_init(&m, numsSize * 2 + 1);

    for (int i = 0; i < numsSize; i++) {
        int idx;
        if (map_get(&m, nums[i], &idx) && i - idx <= k) {
            map_free(&m);
            return 1;
        }
        map_set(&m, nums[i], i);
    }

    map_free(&m);
    return 0;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {1, 2, 3, 1};
    CHECK(containsNearbyDuplicate(n1, 4, 3) == 1);
    printf("✓ 测试1通过: [1,2,3,1], k=3 -> True\n");

    int n2[] = {1, 0, 1, 1};
    CHECK(containsNearbyDuplicate(n2, 4, 1) == 1);
    printf("✓ 测试2通过: [1,0,1,1], k=1 -> True\n");

    int n3[] = {1, 2, 3, 1, 2, 3};
    CHECK(containsNearbyDuplicate(n3, 6, 2) == 0);
    printf("✓ 测试3通过: [1,2,3,1,2,3], k=2 -> False\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
哈希表记录每个数字最后出现的位置。

图示：

    nums = [1, 2, 3, 1], k = 3

    ┌─────────────────────────────────────┐
    │  i=0: num=1, 不在seen中           │
    │       seen = {1: 0}               │
    │                                      │
    │  i=1: num=2, 不在seen中           │
    │       seen = {1: 0, 2: 1}         │
    │                                      │
    │  i=2: num=3, 不在seen中           │
    │       seen = {1: 0, 2: 1, 3: 2}   │
    │                                      │
    │  i=3: num=1, 在seen中！           │
    │       i - seen[1] = 3 - 0 = 3     │
    │       3 <= k=3 ✓                   │
    │       返回 True                     │
    └─────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/