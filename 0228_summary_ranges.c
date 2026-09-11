/*
LeetCode 228. 汇总区间 (Summary Ranges)

题目描述：
给定一个无重复元素的整数数组 nums，返回区间表示的列表。
区间 [a,b] 应该按顺序输出。
如果两个区间相连或有重叠，则按顺序输出合并后的区间。

示例：
输入：nums = [0,1,2,4,5,7]
输出：["0->2","4->5","7"]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char** summaryRanges(int* nums, int numsSize, int* returnSize) {
    if (numsSize == 0) {
        *returnSize = 0;
        return NULL;
    }

    char **res = malloc((size_t)numsSize * sizeof(char*));
    int size = 0;
    int start = 0;

    for (int i = 0; i < numsSize; i++) {
        if (i == numsSize - 1 || (long long)nums[i] + 1 != nums[i + 1]) {
            char buf[64];
            int n;
            if (start == i) {
                n = snprintf(buf, sizeof(buf), "%d", nums[start]);
            } else {
                n = snprintf(buf, sizeof(buf), "%d->%d", nums[start], nums[i]);
            }
            res[size] = malloc((size_t)n + 1);
            memcpy(res[size], buf, (size_t)n + 1);
            size++;
            start = i + 1;
        }
    }

    *returnSize = size;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int strs_eq(char **a, int an, char **b, int bn) {
    if (an != bn) return 0;
    for (int i = 0; i < an; i++)
        if (strcmp(a[i], b[i]) != 0) return 0;
    return 1;
}

int main(void) {
    int size;
    char **r;

    int n1[] = {0, 1, 2, 4, 5, 7};
    r = summaryRanges(n1, 6, &size);
    CHECK(strs_eq(r, size, (char*[]){"0->2", "4->5", "7"}, 3));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    printf("✓ 测试1通过\n");

    int n2[] = {0, 1, 2, 3, 4};
    r = summaryRanges(n2, 5, &size);
    CHECK(strs_eq(r, size, (char*[]){"0->4"}, 1));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    printf("✓ 测试2通过\n");

    int n3[] = {0};
    r = summaryRanges(n3, 1, &size);
    CHECK(strs_eq(r, size, (char*[]){"0"}, 1));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
遍历数组，当发现不连续时，记录当前区间的开始和结束。

图示：

    nums = [0, 1, 2, 4, 5, 7]

    ┌─────────────────────────────────────────┐
    │  i=0: 0, start=0                       │
    │  i=1: 1, 连续                          │
    │  i=2: 2, 连续                          │
    │  i=3: 4, 不连续！                      │
    │       记录 "0->2", start=3              │
    │  i=4: 5, 连续                          │
    │  i=5: 7, 不连续！                      │
    │       记录 "4->5", start=5              │
    │  i=5: 是最后一个元素                    │
    │       记录 "7"                          │
    └─────────────────────────────────────────┘

    结果: ["0->2", "4->5", "7"]

时间复杂度：O(n)
空间复杂度：O(1)（不算输出）
*/