/*
LeetCode 27. 移除元素 (Remove Element)

题目描述：
给你一个数组 nums 和一个值 val，你需要原地移除所有数值等于 val 的元素，
并且不能使用额外的数组空间。返回移除后数组的新长度。

示例：
输入：nums = [3,2,2,3], val = 3
输出：2, nums = [2,2]
*/
#include <stdio.h>
#include <stdlib.h>

int removeElement(int* nums, int numsSize, int val) {
    int slow = 0;
    for (int fast = 0; fast < numsSize; fast++) {
        if (nums[fast] != val) {
            nums[slow] = nums[fast];
            slow++;
        }
    }
    return slow;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int cmp_int(const void *a, const void *b) {
    return (*(const int*)a) - (*(const int*)b);
}

static int eq_sorted(int *a, int *b, int n) {
    int *x = malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int *y = malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    for (int i = 0; i < n; i++) { x[i] = a[i]; y[i] = b[i]; }
    qsort(x, (size_t)n, sizeof(int), cmp_int);
    qsort(y, (size_t)n, sizeof(int), cmp_int);
    int ok = 1;
    for (int i = 0; i < n; i++) if (x[i] != y[i]) ok = 0;
    free(x);
    free(y);
    return ok;
}

int main(void) {
    int n1[] = {3, 2, 2, 3};
    int k = removeElement(n1, 4, 3);
    CHECK(k == 2 && eq_sorted(n1, (int[]){2, 2}, 2));
    printf("✓ 测试1通过: nums=[3,2,2,3], val=3 -> k=2\n");

    int n2[] = {0, 1, 2, 2, 3, 0, 4, 2};
    k = removeElement(n2, 8, 2);
    CHECK(k == 5 && eq_sorted(n2, (int[]){0, 0, 1, 3, 4}, 5));
    printf("✓ 测试2通过: nums=[0,1,2,2,3,0,4,2], val=2 -> k=5\n");

    int n3[] = {1, 1, 1};
    k = removeElement(n3, 3, 1);
    CHECK(k == 0);
    printf("✓ 测试3通过: nums=[1,1,1], val=1 -> k=0\n");

    int n4[] = {1, 2, 3};
    k = removeElement(n4, 3, 4);
    CHECK(k == 3);
    printf("✓ 测试4通过: nums=[1,2,3], val=4 -> k=3\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
使用快慢指针。快指针遍历原数组，慢指针指向下一个要填充的位置。

图示：

    nums = [3, 2, 2, 3], val = 3

    步骤1: fast=0, nums[0]=3 == val，跳过
    ┌──────────────────────┐
    │  3  2  2  3         │
    │  ↑                  │
    │  F                  │
    │  S                  │
    └──────────────────────┘

    步骤2: fast=1, nums[1]=2 != val，保留
    ┌──────────────────────┐
    │  3  2  2  3         │
    │     ↑               │
    │     F               │
    │  ↑  ← 复制          │
    │  S                  │
    └──────────────────────┘
    nums[0] = nums[1] = 2

    步骤3: fast=2, nums[2]=2 != val，保留
    ┌──────────────────────┐
    │  2  2  2  3         │
    │        ↑            │
    │        F            │
    │     ↑  ← 复制       │
    │     S               │
    └──────────────────────┘
    nums[1] = nums[2] = 2

    步骤4: fast=3, nums[3]=3 == val，跳过
    ┌──────────────────────┐
    │  2  2  2  3         │
    │           ↑         │
    │           F         │
    │     S (结束)        │
    └──────────────────────┘

    结果: [2, 2, ...], 返回长度 2

时间复杂度：O(n)
空间复杂度：O(1)
*/
