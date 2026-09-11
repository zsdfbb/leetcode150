/*
LeetCode 122. 买卖股票的最佳时机 II (Best Time to Buy and Sell Stock II)

题目描述：
给你一个数组 prices，其中 prices[i] 是某支股票第 i 天的价格。
你可以随时买入和卖出（必须先买入才能卖出），设计一个算法计算最大利润。
你可以完成尽可能多的交易。

示例：
输入: prices = [7,1,5,3,6,4]
输出: 7
解释: 在第 2 天买入，在第 3 天卖出，利润 5-1=4；
     在第 4 天买入，在第 5 天卖出，利润 6-3=3。总利润 7。
*/
#include <stdio.h>
#include <stdlib.h>

int maxProfit(int* prices, int pricesSize) {
    int profit = 0;
    for (int i = 1; i < pricesSize; i++) {
        if (prices[i] > prices[i - 1])
            profit += prices[i] - prices[i - 1];
    }
    return profit;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int p1[] = {7, 1, 5, 3, 6, 4};
    CHECK(maxProfit(p1, 6) == 7);
    printf("✓ 测试1通过: [7,1,5,3,6,4] -> 7\n");

    int p2[] = {1, 2, 3, 4, 5};
    CHECK(maxProfit(p2, 5) == 4);
    printf("✓ 测试2通过: [1,2,3,4,5] -> 4\n");

    int p3[] = {7, 6, 4, 3, 1};
    CHECK(maxProfit(p3, 5) == 0);
    printf("✓ 测试3通过: [7,6,4,3,1] -> 0\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
贪心算法 - 只要有利润就交易。收集所有上涨的利润。

图示：

    prices = [7, 1, 5, 3, 6, 4]

    ┌─────────────────────────────────────────┐
    │  价格变化：                              │
    │  7 → 1 (下跌，不买)                     │
    │  1 → 5 (上涨，利润 +4)                  │
    │  5 → 3 (下跌，不买)                     │
    │  3 → 6 (上涨，利润 +3)                  │
    │  6 → 4 (下跌，不买)                     │
    │                                          │
    │  总利润 = 4 + 3 = 7                      │
    └─────────────────────────────────────────┘

    可视化：
      7
       \
        1 ─ 5        6
              \      /
               3 ───

    所有上涨段：
    1 → 5: 利润 4
    3 → 6: 利润 3
    总计: 7

为什么这样最优？
- 可以在谷底买入，峰顶卖出
- 等价于收集所有相邻上涨的差值
- 因为 prices[i] - prices[i-1] 只在上涨时为正

时间复杂度：O(n)
空间复杂度：O(1)
*/