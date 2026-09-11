/*
LeetCode 55. 跳跃游戏 (Jump Game)

题目描述：
给你一个非负整数数组 nums，你最初位于数组的第一个下标。数组中的每个元素代表在该位置可以跳跃的最大长度。
判断你是否能够到达最后一个下标。

示例：
输入：nums = [2,3,1,1,4]
输出：true
*/
#include <stdio.h>
#include <stdlib.h>

int canJump(int* nums, int numsSize) {
    int max_reach = 0;

    for (int i = 0; i < numsSize; i++) {
        if (i > max_reach) return 0;
        int reach = i + nums[i];
        if (reach > max_reach) max_reach = reach;
    }

    return 1;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {2, 3, 1, 1, 4};
    CHECK(canJump(n1, 5) == 1);
    printf("✓ 测试1通过\n");

    int n2[] = {3, 2, 1, 0, 4};
    CHECK(canJump(n2, 5) == 0);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
贪心。维护能到达的最远位置，如果当前位置超过最远位置则无法到达。

图示：

    nums = [2, 3, 1, 1, 4]

    ┌─────────────────────────────────────────┐
    │  i=0: max_reach = max(0, 0+2) = 2     │
    │  i=1: max_reach = max(2, 1+3) = 4     │
    │  i=2: max_reach = max(4, 2+1) = 4     │
    │  i=3: max_reach = max(4, 3+1) = 4     │
    │  i=4: 4 <= 4，可以到达                │
    │                                          │
    │  结果: true                             │
    └─────────────────────────────────────────┘

    为什么有效？
    ┌─────────────────────────────────────────┐
    │  只要 max_reach >= 最后索引            │
    │  说明一定能到达终点                     │
    │                                          │
    │  nums = [2, 3, 1, 1, 4]               │
    │  可达范围:                              │
    │  0→[0,2], 1→[0,4]                      │
    │  最终可达[0,4]，包含终点              │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/