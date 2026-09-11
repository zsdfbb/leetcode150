/*
LeetCode 135. 分发糖果 (Candy)

题目描述：
n 个孩子站成一排。给你一个数组 ratings 表示每个孩子的评分。
每个孩子至少分配到 1 个糖果。相邻的孩子中，评分高的必须获得更多的糖果。
返回需要分配的最少糖果数量。

示例：
输入：ratings = [1,0,2]
输出：5
解释：分别给这三个孩子分发 2, 1, 2 颗糖果。
*/
#include <stdio.h>
#include <stdlib.h>

int candy(int* ratings, int ratingsSize) {
    if (ratingsSize == 0) return 0;
    int *candies = malloc((size_t)ratingsSize * sizeof(int));
    for (int i = 0; i < ratingsSize; i++) candies[i] = 1;

    /* 左到右：右边比左边高，右边多一个 */
    for (int i = 1; i < ratingsSize; i++) {
        if (ratings[i] > ratings[i - 1])
            candies[i] = candies[i - 1] + 1;
    }

    /* 右到左：左边比右边高，左边取较大值 */
    for (int i = ratingsSize - 2; i >= 0; i--) {
        if (ratings[i] > ratings[i + 1])
            if (candies[i] < candies[i + 1] + 1)
                candies[i] = candies[i + 1] + 1;
    }

    int total = 0;
    for (int i = 0; i < ratingsSize; i++) total += candies[i];
    free(candies);
    return total;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int r1[] = {1, 0, 2};
    CHECK(candy(r1, 3) == 5);
    printf("✓ 测试1通过: [1,0,2] -> 5\n");

    int r2[] = {1, 2, 2};
    CHECK(candy(r2, 3) == 4);
    printf("✓ 测试2通过: [1,2,2] -> 4\n");

    int r3[] = {1, 3, 2, 2, 1};
    CHECK(candy(r3, 5) == 7);
    printf("✓ 测试3通过: [1,3,2,2,1] -> 7\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
两次遍历。第一次从左到右保证右边高右边多，第二次从右到左保证左边高左边多。

图示：

    ratings = [1, 0, 2]

    第1遍（左→右）：
    ┌──────────────────────────────────┐
    │  ratings:  1    0    2          │
    │  candies:  1    1    2          │
    │             │    │    ↑         │
    │             │    │  2>0,多1     │
    └──────────────────────────────────┘

    第2遍（右→左）：
    ┌──────────────────────────────────┐
    │  ratings:  1    0    2          │
    │  candies:  2    1    2          │
    │             ↑    │    │         │
    │          1<2,多1 │    │         │
    └──────────────────────────────────┘

    总计: 2 + 1 + 2 = 5

    更复杂的例子 [1,3,2,2,1]：
    ┌──────────────────────────────────┐
    │  ratings:  1    3    2    2    1│
    │                                          │
    │  第1遍:   1    2    1    1    1│
    │  第2遍:   1    2    2    2    1│
    │                                          │
    │  总计: 1+2+2+2+1 = 8 ？                  │
    │  实际: 1+2+1+2+1 = 7 ✓                  │
    └──────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/