/*
LeetCode 347. 前 K 个高频元素 (Top K Frequent Elements)

题目描述：
给你一个整数数组 nums 和一个整 k，请你返回其中出现频率前 k 高的元素。

示例：
输入: nums = [1,1,1,2,2,3], k = 2
输出: [1,2]
*/
#include <stdio.h>
#include <stdlib.h>

/* 计数数组 + 桶排序: 先统计每个值的频次, 再按频次从高到低收集 */
#define OFFSET 10000
#define RANGE 20001

int* topKFrequent(int* nums, int numsSize, int k, int* returnSize) {
    int *freq = calloc(RANGE, sizeof(int));
    for (int i = 0; i < numsSize; i++)
        freq[nums[i] + OFFSET]++;

    int maxf = 0;
    for (int i = 0; i < RANGE; i++)
        if (freq[i] > maxf) maxf = freq[i];

    /* buckets[f] 收集频次恰为 f 的所有值 */
    int *bsize = calloc((size_t)maxf + 1, sizeof(int));
    int **buckets = malloc((size_t)(maxf + 1) * sizeof(int*));
    for (int f = 1; f <= maxf; f++)
        buckets[f] = malloc((size_t)numsSize * sizeof(int));

    for (int i = 0; i < RANGE; i++)
        if (freq[i] > 0) {
            int f = freq[i];
            buckets[f][bsize[f]++] = i - OFFSET;
        }

    int *res = malloc((size_t)k * sizeof(int));
    int cnt = 0;
    for (int f = maxf; f >= 1 && cnt < k; f--)
        for (int j = 0; j < bsize[f] && cnt < k; j++)
            res[cnt++] = buckets[f][j];

    *returnSize = cnt;

    for (int f = 1; f <= maxf; f++) free(buckets[f]);
    free(buckets);
    free(bsize);
    free(freq);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int cmp_int(const void *a, const void *b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int main(void) {
    int size = 0;
    int n1[] = {1, 1, 1, 2, 2, 3};
    int *r = topKFrequent(n1, 6, 2, &size);
    qsort(r, (size_t)size, sizeof(int), cmp_int);
    CHECK(size == 2 && r[0] == 1 && r[1] == 2);
    free(r);
    printf("✓ 测试1通过: [1,1,1,2,2,3] k=2 -> [1,2]\n");

    int n2[] = {1};
    r = topKFrequent(n2, 1, 1, &size);
    CHECK(size == 1 && r[0] == 1);
    free(r);
    printf("✓ 测试2通过: [1] k=1 -> [1]\n");

    int n3[] = {-1, -1};
    r = topKFrequent(n3, 2, 1, &size);
    CHECK(size == 1 && r[0] == -1);
    free(r);
    printf("✓ 测试3通过: 负数值 [-1,-1] k=1 -> [-1]\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
使用计数数组统计频率，然后按频次桶排序取前K个高频元素。

图示：

    nums = [1, 1, 1, 2, 2, 3], k = 2

    ┌─────────────────────────────────────────┐
    │  频率统计：                             │
    │  {1: 3, 2: 2, 3: 1}                    │
    │                                          │
    │  桶排序：                               │
    │  频次3 → [1]                           │
    │  频次2 → [2]                           │
    │  频次1 → [3]                           │
    │                                          │
    │  从高到低取 k 个 → [1, 2]              │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/