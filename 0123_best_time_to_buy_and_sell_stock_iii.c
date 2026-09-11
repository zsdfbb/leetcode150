/*
LeetCode 123. 买卖股票的最佳时机 III (Best Time to Buy and Sell Stock III)

题目描述：
给定一个数组，它的第 i 个元素是一支给定的股票在第 i 天的价格。
设计一个算法来计算你所能获取的最大利润。你最多可以完成两笔交易。
注意：你不能同时参与多笔交易（你必须在再次购买前出售掉之前的股票）。

示例：
输入：prices = [3,3,5,0,0,3,1,4]
输出：6
解释：在第 4 天（价格 0）买入，第 6 天（价格 3）卖出，利润 3；
     接着在第 7 天（价格 1）买入，第 8 天（价格 4）卖出，利润 3，总利润 6。

输入：prices = [1,2,3,4,5]
输出：4
解释：在第 1 天买入，第 5 天卖出，利润 4（一笔交易即可赚最多）。
*/
#include <stdio.h>
#include <stdlib.h>

int maxProfit(int* prices, int pricesSize) {
    if (pricesSize == 0) return 0;

    /* 4 个状态：第一次买、第一次卖、第二次买、第二次卖 */
    int buy1 = -prices[0];
    int buy2 = -prices[0];
    int sell1 = 0;
    int sell2 = 0;

    for (int i = 1; i < pricesSize; i++) {
        int p = prices[i];
        if (-p > buy1) buy1 = -p;              /* 第一次买入：当前价更低就买 */
        if (buy1 + p > sell1) sell1 = buy1 + p; /* 第一次卖出：首次买入 + 当前价 */
        if (sell1 - p > buy2) buy2 = sell1 - p; /* 第二次买入：用第一次利润再买 */
        if (buy2 + p > sell2) sell2 = buy2 + p; /* 第二次卖出：总利润 */
    }

    return sell2;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int p1[] = {3, 3, 5, 0, 0, 3, 1, 4};
    CHECK(maxProfit(p1, 8) == 6);
    printf("✓ 测试1通过: [3,3,5,0,0,3,1,4] = 6\n");

    int p2[] = {1, 2, 3, 4, 5};
    CHECK(maxProfit(p2, 5) == 4);
    printf("✓ 测试2通过: [1,2,3,4,5] = 4\n");

    int p3[] = {7, 6, 4, 3, 1};
    CHECK(maxProfit(p3, 5) == 0);
    printf("✓ 测试3通过: [7,6,4,3,1] = 0\n");

    int p4[] = {1, 2, 4, 2, 5, 7, 2, 4, 8, 9};
    CHECK(maxProfit(p4, 10) == 13);
    printf("✓ 测试4通过: [1,2,4,2,5,7,2,4,8,9] = 13\n");

    CHECK(maxProfit(NULL, 0) == 0);
    printf("✓ 测试5通过: [] = 0\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
四个状态机 DP。一次遍历同时维护 4 个状态，分别对应两笔交易的"持有/未持有"。
这其实是 LC 188 中 k=2 的特化版。

状态定义：
    buy1   = 第一次买入后的最大利润（即 -最低买入价）
    sell1  = 完成第一笔交易后的最大利润
    buy2   = 第二次买入后的最大利润（可以用 sell1 的利润来补这次的买入价）
    sell2  = 完成两笔交易后的最大利润（最终答案）

状态转移：
    ┌────────────────────────────────────────────┐
    │  buy1  = max(buy1,  -price)                │
    │  sell1 = max(sell1, buy1 + price)          │
    │  buy2  = max(buy2,  sell1 - price)         │
    │  sell2 = max(sell2, buy2 + price)          │
    └────────────────────────────────────────────┘

    顺序很关键：buy1 → sell1 → buy2 → sell2，
    因为 buy2 依赖本轮的 sell1，而 sell2 依赖本轮的 buy2。

图示（用例 [3,3,5,0,0,3,1,4]）：

    ┌───────────────────────────────────────────────┐
    │  day  price  buy1  sell1  buy2  sell2         │
    │  ───  ─────  ───── ─────  ───── ─────         │
    │   0     3    -3     0     -3     0            │
    │   1     3    -3     0     -3     0            │
    │   2     5    -3     2     -3     2            │
    │   3     0     0     2      2     2            │
    │   4     0     0     2      2     2            │
    │   5     3     0     3      2     5            │
    │   6     1     0     3      2     5            │
    │   7     4     0     4      2     6   ← 答案  │
    └───────────────────────────────────────────────┘

    最优解：
        第 3 天价格 0 买入 → 第 5 天价格 3 卖出（赚 3）
        第 6 天价格 1 买入 → 第 7 天价格 4 卖出（赚 3）
        总利润 6。

时间复杂度：O(n)
空间复杂度：O(1)
*/