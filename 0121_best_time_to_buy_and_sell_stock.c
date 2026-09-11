/*
LeetCode 121. 买卖股票的最佳时机 (Best Time to Buy and Sell Stock)

题目描述：
给定一个数组 prices，它的第 i 个元素 prices[i] 表示一支给定股票第 i 天的价格。
你只能选择某一天买入这只股票，并选择在未来的某一个不同的日子卖出。
设计一个算法来计算你所能获取的最大利润。如果不能获取利润，返回 0。

示例：
输入: prices = [7,1,5,3,6,4]
输出: 5
解释: 在第 2 天买入，在第 5 天卖出，利润 = 6-1 = 5
*/
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int maxProfit(int* prices, int pricesSize) {
    int min_price = INT_MAX;
    int max_profit = 0;

    for (int i = 0; i < pricesSize; i++) {
        if (prices[i] < min_price) min_price = prices[i];
        int profit = prices[i] - min_price;
        if (profit > max_profit) max_profit = profit;
    }
    return max_profit;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int p1[] = {7, 1, 5, 3, 6, 4};
    CHECK(maxProfit(p1, 6) == 5);
    printf("✓ 测试1通过: [7,1,5,3,6,4] -> 5\n");

    int p2[] = {7, 6, 4, 3, 1};
    CHECK(maxProfit(p2, 5) == 0);
    printf("✓ 测试2通过: [7,6,4,3,1] -> 0\n");

    int p3[] = {2, 4, 1};
    CHECK(maxProfit(p3, 3) == 2);
    printf("✓ 测试3通过: [2,4,1] -> 2\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
遍历数组，记录历史最低价格，每天计算当前价格减去最低价格的利润。

图示：

    prices = [7, 1, 5, 3, 6, 4]

    ┌─────────────────────────────────────────┐
    │  天数:   0   1   2   3   4   5         │
    │  价格:   7   1   5   3   6   4         │
    │  最低价: 7   1   1   1   1   1         │
    │  利润:   0   0   4   2   5   4         │
    └─────────────────────────────────────────┘

    详细过程：

    天0: price=7
    ┌──────────────────────┐
    │  min_price = 7       │
    │  profit = 7-7 = 0    │
    └──────────────────────┘

    天1: price=1
    ┌──────────────────────┐
    │  min_price = 1 ✓     │
    │  profit = 1-1 = 0    │
    └──────────────────────┘

    天2: price=5
    ┌──────────────────────┐
    │  min_price = 1       │
    │  profit = 5-1 = 4 ✓  │
    └──────────────────────┘

    天3: price=3
    ┌──────────────────────┐
    │  min_price = 1       │
    │  profit = 3-1 = 2    │
    └──────────────────────┘

    天4: price=6
    ┌──────────────────────┐
    │  min_price = 1       │
    │  profit = 6-1 = 5 ✓✓ │
    └──────────────────────┘

    天5: price=4
    ┌──────────────────────┐
    │  min_price = 1       │
    │  profit = 4-1 = 4    │
    └──────────────────────┘

    最大利润 = 5

时间复杂度：O(n)
空间复杂度：O(1)
*/