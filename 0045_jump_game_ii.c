/*
LeetCode 45. 跳跃游戏 II (Jump Game II)

题目描述：
给定一个长度为 n 的 0 索引整数数组 nums。初始位置为 nums[0]。
数组中的每个元素 nums[i] 表示从索引 i 向前跳转的最大长度。
换句话说，如果你在 nums[i] 处，你可以跳转到任意 nums[i + j] 处的位置，其中 0 <= j <= nums[i]，
而 i + j < n。返回到达 nums[n - 1] 的最小跳跃次数。题目保证可以到达 nums[n - 1]。

示例：
输入：nums = [2,3,1,1,4]
输出：2
解释：跳到下标为 1 的位置，跳 1 步，然后跳 3 步到达最后一个位置。

输入：nums = [2,3,0,1,4]
输出：2
*/
#include <stdio.h>
#include <stdlib.h>

int jump(int* nums, int numsSize) {
    // 边界情况：数组长度为 1，不需要跳跃
    if (numsSize <= 1) return 0;

    // 当前这一跳能到达的最远边界
    int current_end = 0;
    // 在当前这一跳覆盖范围内，下一跳能到达的最远位置
    int farthest = 0;
    // 已经使用的跳跃次数
    int jumps = 0;

    for (int i = 0; i < numsSize - 1; i++) {
        // 在当前位置 i，能跳到的最远位置
        farthest = farthest > i + nums[i] ? farthest : i + nums[i];
        // 到达了当前这一跳的边界，必须再跳一次
        if (i == current_end) {
            jumps++;
            current_end = farthest;
        }
    }

    return jumps;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {2, 3, 1, 1, 4};
    CHECK(jump(n1, 5) == 2);
    printf("✓ 测试1通过: [2,3,1,1,4] -> 2\n");

    int n2[] = {2, 3, 0, 1, 4};
    CHECK(jump(n2, 5) == 2);
    printf("✓ 测试2通过: [2,3,0,1,4] -> 2\n");

    int n3[] = {0};
    CHECK(jump(n3, 1) == 0);
    printf("✓ 测试3通过: 单元素 [0] -> 0\n");

    int n4[] = {1, 1, 1, 1};
    CHECK(jump(n4, 4) == 3);
    printf("✓ 测试4通过: 全1 [1,1,1,1] -> 3\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
贪心。我们不是真的决定每一步跳到哪里，而是维护「当前这一步能跳到的边界」
和「在当前边界内下一步能跳到的最远位置」。当遍历到当前边界时，意味着必须
再跳一次，于是把边界更新为已经计算好的「下一步最远位置」。

图示：

    nums = [2, 3, 1, 1, 4]

    ┌─────────────────────────────────────────┐
    │  索引:  0   1   2   3   4              │
    │  nums:  2   3   1   1   4              │
    │  i+j:   2   4   3   4   8              │
    └─────────────────────────────────────────┘

    贪心过程（只遍历到 n-2，无需处理终点自身）：

    ┌─────────────────────────────────────────┐
    │  i=0: farthest = max(0, 0+2) = 2       │
    │       i == current_end(0) → jumps=1    │
    │       current_end = farthest = 2       │
    │                                          │
    │  i=1: farthest = max(2, 1+3) = 4       │
    │       i != current_end(2)，不增加       │
    │                                          │
    │  i=2: farthest = max(4, 2+1) = 4       │
    │       i == current_end(2) → jumps=2    │
    │       current_end = farthest = 4       │
    │                                          │
    │  i=3: farthest = max(4, 3+1) = 4       │
    │       i != current_end(4)，不增加       │
    │                                          │
    │  循环结束，jumps = 2                    │
    └─────────────────────────────────────────┘

    直观理解：
    ┌─────────────────────────────────────────┐
    │  第 1 跳范围: [0, 2]  必跳一次         │
    │  第 2 跳范围: [3, 4]  必跳一次         │
    │  总跳跃次数: 2                         │
    └─────────────────────────────────────────┘

时间复杂度：O(n) — 单次遍历
空间复杂度：O(1) — 仅使用常数个变量
*/