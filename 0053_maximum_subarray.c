/*
LeetCode 53. 最大子数组和 (Maximum Subarray)

题目描述：
给你一个整数数组 nums，请你找出一个具有最大和的连续子数组（子数组最少包含一个元素），
返回其最大和。

示例：
输入：nums = [-2,1,-3,4,-1,2,1,-5,4]
输出：6
解释：连续子数组 [4,-1,2,1] 的和最大，为 6。
*/
#include <stdio.h>
#include <stdlib.h>

int maxSubArray(int* nums, int numsSize) {
    int max_sum = nums[0];
    int current_sum = nums[0];

    for (int i = 1; i < numsSize; i++) {
        int s1 = nums[i], s2 = current_sum + nums[i];
        current_sum = s1 > s2 ? s1 : s2;
        if (current_sum > max_sum) max_sum = current_sum;
    }

    return max_sum;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    CHECK(maxSubArray(n1, 9) == 6);
    printf("✓ 测试1通过: [-2,1,-3,4,-1,2,1,-5,4] -> 6\n");

    int n2[] = {1};
    CHECK(maxSubArray(n2, 1) == 1);
    printf("✓ 测试2通过: [1] -> 1\n");

    int n3[] = {5, 4, -1, 7, 8};
    CHECK(maxSubArray(n3, 5) == 23);
    printf("✓ 测试3通过: [5,4,-1,7,8] -> 23\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
Kadane 算法。维护当前子数组和，如果当前和为负则重新开始。

图示：

    nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]

    ┌─────────────────────────────────────────┐
    │  i=0: current=-2, max=-2               │
    │  i=1: current=max(1, -2+1)=1, max=1    │
    │  i=2: current=max(-3, 1-3)=-2, max=1   │
    │  i=3: current=max(4, -2+4)=4, max=4    │
    │  i=4: current=max(-1, 4-1)=3, max=4    │
    │  i=5: current=max(2, 3+2)=5, max=5     │
    │  i=6: current=max(1, 5+1)=6, max=6     │
    │  i=7: current=max(-5, 6-5)=1, max=6    │
    │  i=8: current=max(4, 1+4)=5, max=6     │
    │                                          │
    │  最大子数组和 = 6                       │
    └─────────────────────────────────────────┘

关键点：
- 如果 current_sum < 0，不如从当前元素重新开始
- 每一步都更新全局最大值

时间复杂度：O(n)
空间复杂度：O(1)
*/