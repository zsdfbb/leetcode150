/*
LeetCode 1. 两数之和 (Two Sum) - 哈希表解法

题目描述：
给定一个整数数组 nums 和一个整数目标值 target，
请你在该数组中找出和为目标值的那两个整数，并返回它们的数组下标。

示例：
输入: nums = [2, 7, 11, 15], target = 9
输出: [0, 1]
*/
#include <stdio.h>
#include <stdlib.h>

/* 开放寻址哈希表: key 存数组值, value 存下标 */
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
    m->entries = calloc(cap, sizeof(Entry));
}

static void map_free(HashMap *m) {
    free(m->entries);
}

static void map_set(HashMap *m, int key, int value) {
    unsigned h = hash(key, m->cap);
    while (m->entries[h].used) h = (h + 1) % (unsigned)m->cap;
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

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    HashMap m;
    map_init(&m, numsSize * 2);
    for (int i = 0; i < numsSize; i++) {
        int comp = target - nums[i];
        int idx;
        if (map_get(&m, comp, &idx)) {
            int *res = malloc(2 * sizeof(int));
            res[0] = idx;
            res[1] = i;
            *returnSize = 2;
            map_free(&m);
            return res;
        }
        map_set(&m, nums[i], i);
    }
    map_free(&m);
    *returnSize = 0;
    return NULL;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

int main(void) {
    int size;
    int *r;

    int n1[] = {2, 7, 11, 15};
    r = twoSum(n1, 4, 9, &size);
    CHECK(size == 2 && eq(r, (int[]){0, 1}, 2));
    free(r);
    printf("✓ 测试1通过\n");

    int n2[] = {3, 2, 4};
    r = twoSum(n2, 3, 6, &size);
    CHECK(size == 2 && eq(r, (int[]){1, 2}, 2));
    free(r);
    printf("✓ 测试2通过\n");

    int n3[] = {3, 3};
    r = twoSum(n3, 2, 6, &size);
    CHECK(size == 2 && eq(r, (int[]){0, 1}, 2));
    free(r);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
一边遍历一边存储。对于当前元素，查找是否已经存在互补值。

图示：

    nums = [2, 7, 11, 15], target = 9

    ┌─────────────────────────────────────┐
    │  i=0: num=2                        │
    │  complement = 9-2 = 7              │
    │  hash_map = {} → 没找到            │
    │  存入: {2: 0}                       │
    │                                      │
    │  i=1: num=7                        │
    │  complement = 9-7 = 2              │
    │  hash_map = {2: 0} → 找到！        │
    │  返回 [0, 1]                        │
    └─────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/