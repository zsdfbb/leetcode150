/*
LeetCode 125. 验证回文串 (Valid Palindrome)

题目描述：
如果在将所有大写字符转换为小写字符并移除所有非字母数字字符之后，
短语正着读和反着读都一样，则可以认为该短语是一个回文串。

示例：
输入：s = "A man, a plan, a canal: Panama"
输出：true
*/
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int isPalindrome(char* s) {
    int left = 0, right = 0;
    while (s[right]) right++;
    right--;

    while (left < right) {
        while (left < right && !isalnum((unsigned char)s[left])) left++;
        while (left < right && !isalnum((unsigned char)s[right])) right--;
        if (tolower((unsigned char)s[left]) != tolower((unsigned char)s[right]))
            return 0;
        left++;
        right--;
    }
    return 1;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(isPalindrome("A man, a plan, a canal: Panama") == 1);
    printf("✓ 测试1通过\n");

    CHECK(isPalindrome("race a car") == 0);
    printf("✓ 测试2通过\n");

    CHECK(isPalindrome(" ") == 1);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
过滤非字母数字字符，转小写，判断是否回文。
（实现上用左右双指针，跳过非字母数字字符后比较，等价于先过滤再判断。）

图示：

    s = "A man, a plan, a canal: Panama"
         L                          R

    ┌─────────────────────────────────────────┐
    │  过滤后: "amanaplanacanalpanama"       │
    │  反转后: "amanaplanacanalpanama"       │
    │  相等 → 是回文                         │
    │                                          │
    │  双指针逐字符比较：                      │
    │  a==a, m==m, a==a, ... p==p → 全部相等 │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)（只使用两个指针，无需额外缓冲）
*/