"""
LeetCode 121. 买卖股票的最佳时机 (Best Time to Buy and Sell Stock)

题目描述：
给定一个数组 prices，它的第 i 个元素 prices[i] 表示一支给定股票第 i 天的价格。
你只能选择某一天买入这只股票，并选择在未来的某一个不同的日子卖出。
设计一个算法来计算你所能获取的最大利润。如果不能获取利润，返回 0。

示例：
输入：prices = [7,1,5,3,6,4]
输出：5
解释：在第 2 天买入，在第 5 天卖出，利润 = 6-1 = 5
"""

from typing import List


class Solution:
    def maxProfit(self, prices: List[int]) -> int:
        min_price = float('inf')
        max_profit = 0

        for price in prices:
            min_price = min(min_price, price)
            max_profit = max(max_profit, price - min_price)

        return max_profit


def test():
    s = Solution()

    # 测试1
    assert s.maxProfit([7, 1, 5, 3, 6, 4]) == 5
    print("✓ 测试1通过: [7,1,5,3,6,4] -> 5")

    # 测试2
    assert s.maxProfit([7, 6, 4, 3, 1]) == 0
    print("✓ 测试2通过: [7,6,4,3,1] -> 0")

    # 测试3
    assert s.maxProfit([2, 4, 1]) == 2
    print("✓ 测试3通过: [2,4,1] -> 2")

    print("\n所有测试通过!")


"""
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
"""

if __name__ == "__main__":
    test()
