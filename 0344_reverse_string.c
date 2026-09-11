/*
LeetCode 344. 反转字符串 (Reverse String)

题目描述：
编写一个函数，其作用是将输入的字符串反转过来。

示例：
输入: s = ["h","e","l","l","o"]
输出: ["o","l","l","e","h"]
*/
#include <stdio.h>
#include <stdlib.h>

/* LeetCode C 签名: 原地反转字符数组 s[0..sSize-1] */
void reverseString(char* s, int sSize) {
    int left = 0, right = sSize - 1;
    while (left < right) {
        char tmp = s[left];
        s[left] = s[right];
        s[right] = tmp;
        left++;
        right--;
    }
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char s1[] = {'h', 'e', 'l', 'l', 'o'};
    reverseString(s1, 5);
    CHECK(s1[0] == 'o' && s1[1] == 'l' && s1[2] == 'l' && s1[3] == 'e' && s1[4] == 'h');
    printf("✓ 测试1通过\n");

    char s2[] = {'H', 'a', 'n', 'n', 'a', 'h'};
    reverseString(s2, 6);
    CHECK(s2[0] == 'h' && s2[1] == 'a' && s2[2] == 'n' && s2[3] == 'n' && s2[4] == 'a' && s2[5] == 'H');
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
双指针，左右交换。

图示：

    s = ["h", "e", "l", "l", "o"]

    ┌─────────────────────────────────────────┐
    │  初始: [h, e, l, l, o]                │
    │          ↑           ↑                  │
    │          L           R                  │
    │                                          │
    │  交换h,o: [o, e, l, l, h]             │
    │           ↑     ↑                       │
    │           L     R                       │
    │                                          │
    │  交换e,l: [o, l, l, e, h]             │
    │               ↑                         │
    │               L=R                       │
    │                                          │
    │  结果: ["o","l","l","e","h"]           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/