/*
LeetCode 202. 快乐数 (Happy Number)

题目描述：
编写一个算法来判断一个数 n 是否是快乐数。
快乐数定义：对于一个正整数，每一次将该数替换为它每个位置上的数字的平方和，
然后这个过程最终为 1。如果为 1，那么这个数就是快乐数。

示例：
输入: n = 19
输出: true
*/
#include <stdio.h>

static int get_next(int num) {
    int total = 0;
    while (num > 0) {
        int digit = num % 10;
        total += digit * digit;
        num /= 10;
    }
    return total;
}

int isHappy(int n) {
    int slow = n;
    int fast = get_next(n);

    while (fast != 1 && slow != fast) {
        slow = get_next(slow);
        fast = get_next(get_next(fast));
    }

    return fast == 1;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(isHappy(19) == 1);
    printf("✓ 测试1通过\n");

    CHECK(isHappy(2) == 0);
    printf("✓ 测试2通过\n");

    CHECK(isHappy(1) == 1);
    printf("✓ 测试3通过: 1 本身是快乐数\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
快慢指针。如果不是快乐数，会进入循环。

图示：

    n = 19

    ┌─────────────────────────────────────────┐
    │  19 → 1²+9² = 82                      │
    │  82 → 8²+2² = 68                      │
    │  68 → 6²+8² = 100                     │
    │  100 → 1²+0²+0² = 1  ✓ 快乐数！     │
    └─────────────────────────────────────────┘

    非快乐数例子 (n=2):
    ┌─────────────────────────────────────────┐
    │  2 → 4 → 16 → 37 → 58 → 89 → 145     │
    │  → 42 → 20 → 4 → ... (循环)           │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
*/