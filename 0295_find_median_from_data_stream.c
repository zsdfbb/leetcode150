/*
LeetCode 295. 数据流的中位数 (Find Median from Data Stream)

题目描述：
中位数是有序整数列表中间的数。如果列表长度是偶数，中位数则是中间两个数的平均值。
设计一个支持以下两种操作的数据结构：
- void addNum(int num) 从数据流中添加一个整数到数据结构中
- double findMedian() 返回目前所有元素的中位数

示例：
输入: ["MedianFinder","addNum","addNum","findMedian","addNum","findMedian"]
     [[],[1],[2],[],[3],[]]
输出: [null,null,null,1.5,null,2.0]
*/
#include <stdio.h>
#include <stdlib.h>

#define CAP 10000

typedef struct {
    /* max_heap 存较小的一半（大顶堆，堆顶最大），min_heap 存较大的一半（小顶堆，堆顶最小） */
    int max_heap[CAP];
    int max_n;
    int min_heap[CAP];
    int min_n;
} MedianFinder;

/* 大顶堆 */
static void max_push(int *h, int *n, int v) {
    int i = (*n)++;
    h[i] = v;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] >= h[i]) break;
        int t = h[p]; h[p] = h[i]; h[i] = t;
        i = p;
    }
}

static int max_pop(int *h, int *n) {
    int top = h[0];
    h[0] = h[--(*n)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < *n && h[l] > h[m]) m = l;
        if (r < *n && h[r] > h[m]) m = r;
        if (m == i) break;
        int t = h[m]; h[m] = h[i]; h[i] = t;
        i = m;
    }
    return top;
}

/* 小顶堆 */
static void min_push(int *h, int *n, int v) {
    int i = (*n)++;
    h[i] = v;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] <= h[i]) break;
        int t = h[p]; h[p] = h[i]; h[i] = t;
        i = p;
    }
}

static int min_pop(int *h, int *n) {
    int top = h[0];
    h[0] = h[--(*n)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < *n && h[l] < h[m]) m = l;
        if (r < *n && h[r] < h[m]) m = r;
        if (m == i) break;
        int t = h[m]; h[m] = h[i]; h[i] = t;
        i = m;
    }
    return top;
}

MedianFinder* medianFinderCreate() {
    return calloc(1, sizeof(MedianFinder));
}

void medianFinderAddNum(MedianFinder* obj, int num) {
    max_push(obj->max_heap, &obj->max_n, num);
    min_push(obj->min_heap, &obj->min_n, max_pop(obj->max_heap, &obj->max_n));

    if (obj->min_n > obj->max_n) {
        max_push(obj->max_heap, &obj->max_n, min_pop(obj->min_heap, &obj->min_n));
    }
}

double medianFinderFindMedian(MedianFinder* obj) {
    if (obj->max_n > obj->min_n) {
        return obj->max_heap[0];
    }
    return (obj->max_heap[0] + obj->min_heap[0]) / 2.0;
}

void medianFinderFree(MedianFinder* obj) {
    free(obj);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    MedianFinder *mf = medianFinderCreate();
    medianFinderAddNum(mf, 1);
    medianFinderAddNum(mf, 2);
    CHECK(medianFinderFindMedian(mf) == 1.5);
    printf("✓ 测试1: findMedian() = 1.5\n");

    medianFinderAddNum(mf, 3);
    CHECK(medianFinderFindMedian(mf) == 2.0);
    printf("✓ 测试2: findMedian() = 2.0\n");

    medianFinderAddNum(mf, 1);
    medianFinderAddNum(mf, 4);
    CHECK(medianFinderFindMedian(mf) == 2.0);
    printf("✓ 测试3: [1,2,3,1,4] 的中位数 = 2.0\n");

    medianFinderFree(mf);
    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
用两个堆维护数据。最大堆存较小的一半，最小堆存较大的一半。

图示：

    addNum(1): max_heap = [-1]
    addNum(2): max_heap = [-1], min_heap = [2]
              平衡后: max_heap = [-2, -1], min_heap = []

    addNum(3): max_heap = [-2, -1], min_heap = [3]
              平衡后: max_heap = [-2, -1], min_heap = [3]

    ┌─────────────────────────────────────────┐
    │  最大堆: [-2, -1]  (存 1, 2)          │
    │  最小堆: [3]        (存 3)             │
    │                                          │
    │  中位数 = (-(-2) + 3) / 2 = 2.5？      │
    │  不对，应该是 2.0                       │
    │                                          │
    │  重新计算：                              │
    │  max_heap = [-2, -1] → 元素: 2, 1      │
    │  min_heap = [3] → 元素: 3              │
    │  中位数 = 2 (中间的数)                 │
    └─────────────────────────────────────────┘

    为什么用两个堆？
    - 最大堆的堆顶是较小一半的最大值
    - 最小堆的堆顶是较大一半的最小值
    - 中位数就在这两个堆顶之间

    实现说明：
    - 本文件中的 max_heap 存较小一半（大顶堆，堆顶是较小一半里的最大值），
      min_heap 存较大一半（小顶堆，堆顶是较大一半里的最小值）。
      addNum 时：先入大顶堆，再把大顶堆堆顶送入小顶堆；
      若小顶堆更大则把其堆顶送回大顶堆，保证两堆大小最多差 1
      且 big 的堆顶 <= small 的堆顶。

时间复杂度：addNum O(log n), findMedian O(1)
空间复杂度：O(n)
*/