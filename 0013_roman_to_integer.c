/*
LeetCode 13. 罗马数字转整数 (Roman to Integer)

题目描述：
罗马数字包含以下七种字符：I，V，X，L，C，D 和 M。
字符          数值
I             1
V             5
X             10
L             50
C             100
D             500
M             1000
例如，罗马数字 2 写做 II ，即为两个并列的 1。12 写做 XII ，即为 X + II 。
27 写做 XXVII, 即为 XX + V + II 。
通常情况下，罗马数字中小的数字在大的数字的右边。但也存在特例：
I 可以放在 V (5) 和 X (10) 的左边，来表示 4 和 9。
X 可以放在 L (50) 和 C (100) 的左边，来表示 40 和 90。
C 可以放在 D (500) 和 M (1000) 的左边，来表示 400 和 900。
给定一个罗马数字，将其转换成整数。

示例：
输入: s = "III"
输出: 3

输入: s = "IV"
输出: 4
*/
#include <stdio.h>
#include <string.h>

static int val(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default:  return 0;
    }
}

int romanToInt(char *s) {
    int n = (int)strlen(s);
    int total = 0;
    for (int i = 0; i < n - 1; i++) {
        if (val(s[i]) < val(s[i + 1])) {
            total -= val(s[i]);
        } else {
            total += val(s[i]);
        }
    }
    return total + val(s[n - 1]);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(romanToInt("III") == 3);
    printf("✓ 测试1通过: III = 3\n");

    CHECK(romanToInt("IV") == 4);
    printf("✓ 测试2通过: IV = 4\n");

    CHECK(romanToInt("IX") == 9);
    printf("✓ 测试3通过: IX = 9\n");

    CHECK(romanToInt("LVIII") == 58);
    printf("✓ 测试4通过: LVIII = 58\n");

    CHECK(romanToInt("MCMXCIV") == 1994);
    printf("✓ 测试5通过: MCMXCIV = 1994\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
一次扫描。遇到"小数字在左、大数字在右"时（即减法规则 IV/IX/XL/XC/CD/CM），
做减法；其余情况做加法。

图示：

    s = "MCMXCIV"

    ┌─────────────────────────────────────────┐
    │  字符:  M   C   M   X   C   I   V      │
    │  数值: 1000 100 1000 10  100  1   5   │
    │  规则:  +   -    +   -   -   -   +   │
    │  累加: 1000 900 1900 1890 1790 1789 1794│
    └─────────────────────────────────────────┘

    判定方式：当前字符值 < 下一个字符值 → 减法；否则加法。
    最后一个字符单独加（因为没有"下一个"了）。

时间复杂度：O(n)
空间复杂度：O(1)（字典大小固定，与输入长度无关）。
*/