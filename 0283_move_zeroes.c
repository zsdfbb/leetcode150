/*
LeetCode 283. 移动零 (Move Zeroes)

题目描述：
给定一个数组 nums，编写一个函数将所有 0 移动到数组的末尾，同时保持非零元素的相对顺序。

示例：
输入: nums = [0,1,0,3,12]
输出: [1,3,12,0,0]
*/
#include <stdio.h>
#include <stdlib.h>

void moveZeroes(int* nums, int numsSize) {
    int slow = 0;

    for (int fast = 0; fast < numsSize; fast++) {
        if (nums[fast] != 0) {
            int tmp = nums[slow];
            nums[slow] = nums[fast];
            nums[fast] = tmp;
            slow++;
        }
    }
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

int main(void) {
    int n1[] = {0, 1, 0, 3, 12};
    moveZeroes(n1, 5);
    CHECK(eq(n1, (int[]){1, 3, 12, 0, 0}, 5));
    printf("✓ 测试1通过\n");

    int n2[] = {0};
    moveZeroes(n2, 1);
    CHECK(eq(n2, (int[]){0}, 1));
    printf("✓ 测试2通过\n");

    int n3[] = {2, 1};
    moveZeroes(n3, 2);
    CHECK(eq(n3, (int[]){2, 1}, 2));
    printf("✓ 测试3通过: 无零元素保持相对顺序\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
双指针。slow 指向下一个非零元素应该放的位置。

图示：

    nums = [0, 1, 0, 3, 12]

    ┌─────────────────────────────────────────┐
    │  fast=0: 0, 跳过                       │
    │  fast=1: 1 ≠ 0, 交换 nums[0]和nums[1] │
    │          [1, 0, 0, 3, 12], slow=1      │
    │  fast=2: 0, 跳过                       │
    │  fast=3: 3 ≠ 0, 交换 nums[1]和nums[3] │
    │          [1, 3, 0, 0, 12], slow=2      │
    │  fast=4: 12 ≠ 0, 交换 nums[2]和nums[4]│
    │          [1, 3, 12, 0, 0], slow=3      │
    │                                          │
    │  结果: [1, 3, 12, 0, 0]                │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/