/*
LeetCode 128. 最长连续序列 (Longest Consecutive Sequence)

题目描述：
给定一个未排序的整数数组 nums，找出数字连续的最长序列的长度。
要求算法的时间复杂度为 O(n)。

示例：
输入：nums = [100,4,200,1,3,2]
输出：4
解释：最长数字连续序列是 [1, 2, 3, 4]，长度为 4。
*/
#include <stdio.h>
#include <stdlib.h>

/* 开放寻址整数哈希集合：key 存元素本身 */
typedef struct {
    int key;
    int used;
} SetEntry;

typedef struct {
    SetEntry *entries;
    int cap;
    int size;
} IntSet;

static unsigned set_hash(int key, int cap) {
    /* 对负数取模需转成无符号 */
    return (unsigned)key * 2654435761u % (unsigned)cap;
}

static void set_init(IntSet *s, int cap) {
    s->cap = cap;
    s->size = 0;
    s->entries = calloc((size_t)cap, sizeof(SetEntry));
}

static void set_free(IntSet *s) {
    free(s->entries);
}

static int set_contains(IntSet *s, int key) {
    unsigned h = set_hash(key, s->cap);
    while (s->entries[h].used) {
        if (s->entries[h].key == key) return 1;
        h = (h + 1) % (unsigned)s->cap;
    }
    return 0;
}

static void set_insert(IntSet *s, int key) {
    unsigned h = set_hash(key, s->cap);
    while (s->entries[h].used) {
        if (s->entries[h].key == key) return; /* 已存在 */
        h = (h + 1) % (unsigned)s->cap;
    }
    s->entries[h].key = key;
    s->entries[h].used = 1;
    s->size++;
}

int longestConsecutive(int* nums, int numsSize) {
    IntSet s;
    set_init(&s, numsSize * 2 > 0 ? numsSize * 2 : 1);

    for (int i = 0; i < numsSize; i++)
        set_insert(&s, nums[i]);

    int best = 0;
    for (int i = 0; i < s.cap; i++) {
        if (!s.entries[i].used) continue;
        int num = s.entries[i].key;
        /* 只有 num 是序列起点（num-1 不在集合中）才开始数 */
        if (set_contains(&s, num - 1)) continue;

        int current = num;
        int current_len = 1;
        while (set_contains(&s, current + 1)) {
            current += 1;
            current_len += 1;
        }
        if (current_len > best) best = current_len;
    }

    set_free(&s);
    return best;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {100, 4, 200, 1, 3, 2};
    CHECK(longestConsecutive(n1, 6) == 4);
    printf("✓ 测试1通过: [100,4,200,1,3,2] -> 4\n");

    int n2[] = {0, 3, 7, 2, 5, 8, 4, 6, 0, 1};
    CHECK(longestConsecutive(n2, 10) == 9);
    printf("✓ 测试2通过: [0,3,7,2,5,8,4,6,0,1] -> 9\n");

    CHECK(longestConsecutive(NULL, 0) == 0);
    printf("✓ 测试3通过: [] -> 0\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
只有当 num 是序列起点（num-1 不在集合中）时才开始计数。
这样确保每个元素只被访问一次。

图示：

    nums = [100, 4, 200, 1, 3, 2]

    ┌─────────────────────────────────────────┐
    │  num_set = {1, 2, 3, 4, 100, 200}      │
    │                                          │
    │  检查每个数是否是序列起点：              │
    │  100: 99 不在 → 是起点                  │
    │        101 不在 → 长度 = 1              │
    │                                          │
    │  4: 3 在 → 不是起点，跳过              │
    │                                          │
    │  200: 199 不在 → 是起点                │
    │         201 不在 → 长度 = 1            │
    │                                          │
    │  1: 0 不在 → 是起点                     │
    │      2 在 → 长度 = 2                    │
    │      3 在 → 长度 = 3                    │
    │      4 在 → 长度 = 4                    │
    │      5 不在 → 结束                      │
    │                                          │
    │  最大长度 = 4                            │
    └─────────────────────────────────────────┘

为什么只从起点开始？
- 避免重复计算
- 每个序列只被遍历一次
- 保证 O(n) 时间复杂度

时间复杂度：O(n)
空间复杂度：O(n)
*/