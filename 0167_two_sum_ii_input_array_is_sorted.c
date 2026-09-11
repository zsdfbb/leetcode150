/*
LeetCode 167. 两数之和 II - 输入有序数组 (Two Sum II - Input Array Is Sorted)

题目描述：
给你一个下标从 1 开始的整数数组 numbers，该数组已按非递减顺序排列。
请你从数组中找出两个数，满足它们的和等于目标数 target。
返回这两个数的下标 index1 和 index2（index1 < index2）。

示例：
输入：numbers = [2,7,11,15], target = 9
输出：[1,2]
*/
#include <stdio.h>
#include <stdlib.h>

int* twoSum(int* numbers, int numbersSize, int target, int* returnSize) {
    int left = 0, right = numbersSize - 1;

    while (left < right) {
        int total = numbers[left] + numbers[right];
        if (total == target) {
            int *res = malloc(2 * sizeof(int));
            res[0] = left + 1;
            res[1] = right + 1;
            *returnSize = 2;
            return res;
        } else if (total < target) {
            left++;
        } else {
            right--;
        }
    }
    *returnSize = 0;
    return NULL;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

int main(void) {
    int size;
    int *r;

    int n1[] = {2, 7, 11, 15};
    r = twoSum(n1, 4, 9, &size);
    CHECK(size == 2 && eq(r, (int[]){1, 2}, 2));
    free(r);
    printf("✓ 测试1通过: [2,7,11,15], target=9 -> [1,2]\n");

    int n2[] = {2, 3, 4};
    r = twoSum(n2, 3, 6, &size);
    CHECK(size == 2 && eq(r, (int[]){1, 3}, 2));
    free(r);
    printf("✓ 测试2通过: [2,3,4], target=6 -> [1,3]\n");

    int n3[] = {-1, 0};
    r = twoSum(n3, 2, -1, &size);
    CHECK(size == 2 && eq(r, (int[]){1, 2}, 2));
    free(r);
    printf("✓ 测试3通过: [-1,0], target=-1 -> [1,2]\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
双指针。因为数组有序，根据当前和的大小移动指针。

图示：

    numbers = [2, 7, 11, 15], target = 9

    步骤1: left=0, right=3
    ┌──────────────────────────────┐
    │  2   7   11   15           │
    │  ↑                   ↑      │
    │  L                   R      │
    │                              │
    │  sum = 2 + 15 = 17 > 9     │
    │  R--                         │
    └──────────────────────────────┘

    步骤2: left=0, right=2
    ┌──────────────────────────────┐
    │  2   7   11   15           │
    │  ↑           ↑              │
    │  L           R              │
    │                              │
    │  sum = 2 + 11 = 13 > 9     │
    │  R--                         │
    └──────────────────────────────┘

    步骤3: left=0, right=1
    ┌──────────────────────────────┐
    │  2   7   11   15           │
    │  ↑   ↑                      │
    │  L   R                      │
    │                              │
    │  sum = 2 + 7 = 9 ✓         │
    │  返回 [1, 2]                │
    └──────────────────────────────┘

    为什么移动指针？
    - sum < target: 左指针右移，和会变大
    - sum > target: 右指针左移，和会变小

时间复杂度：O(n)
空间复杂度：O(1)
*/