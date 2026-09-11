/*
LeetCode 26. 删除有序数组中的重复项 (Remove Duplicates from Sorted Array)

题目描述：
给你一个升序排列的数组 nums，请你原地删除重复出现的元素，
使每个元素只出现一次，返回删除后数组的新长度。

示例：
输入：nums = [1,1,2]
输出：2, nums = [1,2]
*/
#include <stdio.h>
#include <stdlib.h>

int removeDuplicates_v1(int* nums, int numsSize) {
    if (numsSize == 0) return 0;

    int slow = 0;
    for (int fast = 1; fast < numsSize; fast++) {
        if (nums[fast] != nums[slow]) {
            slow++;
            nums[slow] = nums[fast];
        }
    }
    return slow + 1;
}

int removeDuplicates(int* nums, int numsSize) {
    int slow = 1;
    int fast = 1;

    while (fast < numsSize) {
        if (nums[fast] == nums[slow]) {
            fast ++;
        } else {
            nums[slow-1] = nums[fast++];
        }
    }
    return slow;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

int main(void) {
    int n1[] = {1, 1, 2};
    int k = removeDuplicates(n1, 3);
    CHECK(k == 2 && eq(n1, (int[]){1, 2}, 2));
    printf("✓ 测试1通过: [1,1,2] -> k=2, nums=[1,2]\n");

    int n2[] = {0, 0, 1, 1, 1, 2, 3, 3};
    k = removeDuplicates(n2, 8);
    CHECK(k == 4 && eq(n2, (int[]){0, 1, 2, 3}, 4));
    printf("✓ 测试2通过: [0,0,1,1,1,2,3,3] -> k=4, nums=[0,1,2,3]\n");

    int n3[] = {1};
    k = removeDuplicates(n3, 1);
    CHECK(k == 1);
    printf("✓ 测试3通过: [1] -> k=1\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
快慢指针。快指针遍历数组，慢指针指向下一个不重复元素的位置。

图示：

    nums = [0, 0, 1, 1, 1, 2, 3, 3]

    初始: slow=0, fast=1
    ┌──────────────────────────────────┐
    │  0  0  1  1  1  2  3  3        │
    │  S  F                           │
    └──────────────────────────────────┘

    fast=1: nums[1]=0 == nums[0]=0，跳过
    fast=2: nums[2]=1 != nums[0]=0
    ┌──────────────────────────────────┐
    │  0  0  1  1  1  2  3  3        │
    │  S     F                        │
    │  ↓    (slow++)                  │
    │  0  1  1  1  1  2  3  3        │
    │     S     F                     │
    └──────────────────────────────────┘

    fast=3,4: nums[3,4]=1 == nums[1]=1，跳过
    fast=5: nums[5]=2 != nums[1]=1
    ┌──────────────────────────────────┐
    │  0  1  1  1  1  2  3  3        │
    │     S        F                  │
    │     ↓    (slow++)               │
    │  0  1  2  1  1  2  3  3        │
    │        S     F                  │
    └──────────────────────────────────┘

    ... 继续直到 fast 遍历完

    结果: [0, 1, 2, 3, ...], 返回长度 4

时间复杂度：O(n)
空间复杂度：O(1)
*/
