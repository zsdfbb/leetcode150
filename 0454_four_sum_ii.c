/*
LeetCode 454. 四数相加 II (4Sum II)

题目描述：
给你四个整数数组 nums1、nums2、nums3 和 nums4，数组长度都是 n，
请你返回有多少元组 (i, j, k, l) 使得 nums1[i] + nums2[j] + nums3[k] + nums4[l] == 0。

示例：
输入：nums1 = [1,2], nums2 = [-2,-1], nums3 = [-1,2], nums4 = [0,2]
输出：2
*/
#include <stdio.h>
#include <stdlib.h>

/* 开放寻址哈希表: 统计某个和出现的次数 */
typedef struct {
    int key;
    int count;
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

static void map_put(HashMap *m, int key) {
    unsigned h = hash(key, m->cap);
    while (m->entries[h].used && m->entries[h].key != key) h = (h + 1) % (unsigned)m->cap;
    if (!m->entries[h].used) {
        m->entries[h].key = key;
        m->entries[h].count = 0;
        m->entries[h].used = 1;
    }
    m->entries[h].count++;
}

static int map_get(HashMap *m, int key) {
    unsigned h = hash(key, m->cap);
    while (m->entries[h].used) {
        if (m->entries[h].key == key) return m->entries[h].count;
        h = (h + 1) % (unsigned)m->cap;
    }
    return 0;
}

int fourSumCount(int *nums1, int nums1Size, int *nums2, int nums2Size,
                 int *nums3, int nums3Size, int *nums4, int nums4Size) {
    int cap = nums1Size * nums2Size * 2;
    if (cap < 1) cap = 1;
    HashMap m;
    map_init(&m, cap);

    for (int i = 0; i < nums1Size; i++)
        for (int j = 0; j < nums2Size; j++)
            map_put(&m, nums1[i] + nums2[j]);

    long long ans = 0;
    for (int i = 0; i < nums3Size; i++)
        for (int j = 0; j < nums4Size; j++) {
            long long comp = 0LL - (long long)nums3[i] - (long long)nums4[j];
            ans += map_get(&m, (int)comp);
        }

    map_free(&m);
    return (int)ans;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {1, 2};
    int n2[] = {-2, -1};
    int n3[] = {-1, 2};
    int n4[] = {0, 2};
    CHECK(fourSumCount(n1, 2, n2, 2, n3, 2, n4, 2) == 2);
    printf("✓ 测试通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
分组+哈希。将四个数组分成两组，统计前两组的和，再查找后两组的互补值。

图示：

    nums1 = [1, 2], nums2 = [-2, -1]
    nums3 = [-1, 2], nums4 = [0, 2]

    ┌─────────────────────────────────────────┐
    │  第1组 (nums1+nums2) 所有和：          │
    │  1+(-2) = -1                           │
    │  1+(-1) = 0                            │
    │  2+(-2) = 0                            │
    │  2+(-1) = 1                            │
    │                                          │
    │  ab_sum = {-1:1, 0:2, 1:1}             │
    │                                          │
    │  第2组 (nums3+nums4) 查找互补：        │
    │  (-1)+0 = -1, 找 1 → 有1个            │
    │  (-1)+2 = 1, 找 -1 → 有1个            │
    │  2+0 = 2, 找 -2 → 没有                │
    │  2+2 = 4, 找 -4 → 没有                │
    │                                          │
    │  总计 = 1 + 1 = 2                       │
    └─────────────────────────────────────────┘

时间复杂度：O(n²)
空间复杂度：O(n²)
*/