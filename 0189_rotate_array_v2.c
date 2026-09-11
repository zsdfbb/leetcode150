/*
LeetCode 189. 轮转数组 (Rotate Array) - v2

题目描述：
给你一个数组，将数组中的元素向右轮转 k 个位置，其中 k 是非负数。

示例：
输入: nums = [1,2,3,4,5,6,7], k = 3
输出: [5,6,7,1,2,3,4]
*/
#include <stdio.h>

static void reverse(int *nums, int l, int r) {
    while (l < r) {
        int tmp = nums[l];
        nums[l] = nums[r];
        nums[r] = tmp;
        l++;
        r--;
    }
}

void rotate(int* nums, int numsSize, int k) {
    if (numsSize <= 1) return;
    k %= numsSize;

    reverse(nums, 0, numsSize - 1);
    reverse(nums, 0, k - 1);
    reverse(nums, k, numsSize - 1);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int nums[] = {1, 2, 3, 4, 5, 6, 7};
    rotate(nums, 7, 3);
    int expect1[] = {5, 6, 7, 1, 2, 3, 4};
    for (int i = 0; i < 7; i++) CHECK(nums[i] == expect1[i]);
    printf("✓ 测试1通过\n");

    int nums2[] = {-1, -100, 3, 99};
    rotate(nums2, 4, 2);
    int expect2[] = {3, 99, -1, -100};
    for (int i = 0; i < 4; i++) CHECK(nums2[i] == expect2[i]);
    printf("✓ 测试2通过\n");

    int nums3[] = {1, 2, 3};
    rotate(nums3, 3, 6); /* k > n，取模 */
    int expect3[] = {1, 2, 3};
    for (int i = 0; i < 3; i++) CHECK(nums3[i] == expect3[i]);
    printf("✓ 测试3通过: k > n 取模\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
三次翻转。先整体翻转，再分别翻转前k个和后n-k个。

图示：

    nums = [1, 2, 3, 4, 5, 6, 7], k = 3

    ┌─────────────────────────────────────────┐
    │  第1步: 整体翻转                       │
    │  [7, 6, 5, 4, 3, 2, 1]                │
    │                                          │
    │  第2步: 翻转前k=3个                    │
    │  [5, 6, 7, 4, 3, 2, 1]                │
    │                                          │
    │  第3步: 翻转后n-k=4个                  │
    │  [5, 6, 7, 1, 2, 3, 4]                │
    │                                          │
    │  结果: [5, 6, 7, 1, 2, 3, 4]          │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/