/*
LeetCode 416. 分割等和子集 (Partition Equal Subset Sum)

题目描述：
给你一个 只包含正整数 的 非空 数组 nums。请你判断是否可以将这个数组分割成两个子集，使得两个子集的元素和相等。

示例：
输入: nums = [1,5,11,5]
输出: true
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool canPartition(int* nums, int numsSize) {
    int total = 0;
    for (int i = 0; i < numsSize; i++) total += nums[i];
    if (total % 2 != 0) return false;           /* 和为奇数不可能平分 */

    int target = total / 2;
    /* dp[j] 表示能否选出若干元素使其和为 j (0-1 背包, 一维滚动) */
    char *dp = calloc((size_t)target + 1, 1);
    dp[0] = 1;

    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];
        for (int j = target; j >= num; j--) {   /* 倒序保证每个数只用一次 */
            if (dp[j - num]) dp[j] = 1;
        }
    }

    int result = dp[target];
    free(dp);
    return result;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {1, 5, 11, 5};
    CHECK(canPartition(n1, 4) == true);
    printf("✓ 测试1通过\n");

    int n2[] = {1, 2, 3, 5};
    CHECK(canPartition(n2, 4) == false);
    printf("✓ 测试2通过\n");

    int n3[] = {5};
    CHECK(canPartition(n3, 1) == false);
    printf("✓ 测试3通过: 单元素奇数\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
0-1背包。判断是否能从数组中选出若干数，使其和为 total/2。

图示：

    nums = [1, 5, 11, 5], total = 22, target = 11

    ┌─────────────────────────────────────────┐
    │  dp[j] 表示能否组成和为 j             │
    │                                          │
    │  dp[0] = True                           │
    │  num=1: dp[1]=True                     │
    │  num=5: dp[5]=True, dp[6]=True        │
    │  num=11: dp[11]=True                   │
    │                                          │
    │  结果: dp[11] = True                   │
    │  子集: [1,5,5] 和 [11]                 │
    └─────────────────────────────────────────┘

时间复杂度：O(n × target)
空间复杂度：O(target)
*/