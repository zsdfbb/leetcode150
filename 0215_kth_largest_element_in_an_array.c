/*
LeetCode 215. 数组中的第K个最大元素 (Kth Largest Element in an Array)

题目描述：
给定整数数组 nums 和整数 k，请返回数组中第 k 个最大的元素。
请注意，你需要找的是数组排序后的第 k 个最大的元素，而不是第 k 个不同的元素。

示例：
输入：nums = [3,2,1,5,6,4], k = 2
输出：5
*/
#include <stdio.h>
#include <stdlib.h>

/* 维护一个大小为 k 的最小堆，堆顶即第 k 大的元素 */
static void heap_up(int *h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] <= h[i]) break;
        int t = h[p];
        h[p] = h[i];
        h[i] = t;
        i = p;
    }
}

static void heap_down(int *h, int n) {
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < n && h[l] < h[m]) m = l;
        if (r < n && h[r] < h[m]) m = r;
        if (m == i) break;
        int t = h[m];
        h[m] = h[i];
        h[i] = t;
        i = m;
    }
}

int findKthLargest(int* nums, int numsSize, int k) {
    int *heap = malloc((size_t)k * sizeof(int));
    int size = 0;

    for (int i = 0; i < numsSize; i++) {
        if (size < k) {
            heap[size++] = nums[i];
            heap_up(heap, size - 1);
        } else if (nums[i] > heap[0]) {
            heap[0] = nums[i];
            heap_down(heap, k);
        }
    }

    int ans = heap[0];
    free(heap);
    return ans;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {3, 2, 1, 5, 6, 4};
    CHECK(findKthLargest(n1, 6, 2) == 5);
    printf("✓ 测试1通过\n");

    int n2[] = {3, 2, 3, 1, 2, 4, 5, 5, 6};
    CHECK(findKthLargest(n2, 9, 4) == 4);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
使用最小堆维护k个最大元素。

图示：

    nums = [3, 2, 1, 5, 6, 4], k = 2

    ┌─────────────────────────────────────────┐
    │  构建大小为k的最小堆：                 │
    │  依次加入: 3, 2, 1 → 堆:[1,2,3]      │
    │  加入5: 5>1, 替换 → 堆:[2,3,5]       │
    │  加入6: 6>2, 替换 → 堆:[3,5,6]       │
    │  加入4: 4>3, 替换 → 堆:[4,5,6]       │
    │                                          │
    │  堆顶 = 4, 但这不是第2大              │
    │  实际: nlargest(2) = [6,5], 取[-1]=5  │
    └─────────────────────────────────────────┘

时间复杂度：O(n log k)
空间复杂度：O(k)
*/