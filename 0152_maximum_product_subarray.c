/*
LeetCode 152. 乘积最大子数组 (Maximum Product Subarray)

题目描述：
给你一个整数数组 nums，请你找出数组中乘积最大的非空连续子数组（该子数组中至少包含一个数字），
并返回该子数组所对应的乘积。

示例：
输入：nums = [2,3,-2,4]
输出：6
*/
#include <stdio.h>
#include <stdlib.h>

int maxProduct(int* nums, int numsSize) {
    int result = nums[0];
    int cur_min = 1, cur_max = 1;

    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];
        /* 先取旧值, 避免 cur_min 更新影响 cur_max 的求值 */
        int temp = cur_max * num;
        int t2 = cur_min * num;

        int new_max = num;
        if (temp > new_max) new_max = temp;
        if (t2 > new_max) new_max = t2;

        int new_min = num;
        if (temp < new_min) new_min = temp;
        if (t2 < new_min) new_min = t2;

        cur_max = new_max;
        cur_min = new_min;
        if (cur_max > result) result = cur_max;
    }
    return result;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int a1[] = {2, 3, -2, 4};
    CHECK(maxProduct(a1, 4) == 6);
    printf("✓ 测试1通过: [2,3,-2,4] = 6\n");

    int a2[] = {-2, 0, -1};
    CHECK(maxProduct(a2, 3) == 0);
    printf("✓ 测试2通过: [-2,0,-1] = 0\n");

    int a3[] = {-2};
    CHECK(maxProduct(a3, 1) == -2);
    printf("✓ 测试3通过: [-2] = -2\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
动态规划，同时维护最大值和最小值（负数可能翻转）。

图示：

    nums = [2, 3, -2, 4]

    ┌─────────────────────────────────────────┐
    │  num=2:  cur_max=2,  cur_min=2         │
    │  num=3:  cur_max=6,  cur_min=2         │
    │  num=-2: cur_max=-2, cur_min=-12       │
    │          (3*-2=-6 < 2*-2=-4 < 6)       │
    │  num=4:  cur_max=4,  cur_min=-48       │
    │          (-2*4=-8 > -12*4=-48)         │
    │                                          │
    │  结果: max(2, 6, 6, 4) = 6             │
    └─────────────────────────────────────────┘

    为什么需要维护最小值？
    ┌─────────────────────────────────────────┐
    │  负数 × 负数 = 正数                    │
    │  当前最小的负数 × 下一个负数可能最大   │
    │                                          │
    │  例如: [-2, -3]                         │
    │  -2 × -3 = 6 (最大乘积)               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/