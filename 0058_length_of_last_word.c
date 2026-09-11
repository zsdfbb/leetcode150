/*
LeetCode 58. 最后一个单词的长度 (Length of Last Word)

题目描述：
给你一个字符串 s，由若干单词组成，单词前后用一些空格字符隔开。
返回字符串中最后一个单词的长度。
单词 是指仅由字母组成、不包含任何空格字符的最大子字符串。

示例：
输入：s = "Hello World"
输出：5
解释：最后一个单词是 "World"，长度为 5。

输入：s = "   fly me   to   the moon  "
输出：4
解释：最后一个单词是 "moon"，长度为 4。
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int lengthOfLastWord(char* s) {
    size_t i = strlen(s);

    /* 跳过末尾空格 */
    while (i > 0 && s[i - 1] == ' ') i--;

    /* 计数最后一个单词的长度 */
    int length = 0;
    while (i > 0 && s[i - 1] != ' ') {
        length++;
        i--;
    }

    return length;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(lengthOfLastWord("Hello World") == 5);
    printf("✓ 测试1通过: Hello World -> 5\n");

    CHECK(lengthOfLastWord("   fly me   to   the moon  ") == 4);
    printf("✓ 测试2通过: 末尾含多个空格 -> moon = 4\n");

    CHECK(lengthOfLastWord("a") == 1);
    printf("✓ 测试3通过: 单字符\n");

    CHECK(lengthOfLastWord("a ") == 1);
    printf("✓ 测试4通过: 单字符 + 末尾空格\n");

    CHECK(lengthOfLastWord("   ") == 0);
    printf("✓ 测试5通过: 全空格边界\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
从右向左扫描。第一阶段跳过所有末尾空格；第二阶段计数连续的字母个数，
遇到空格或越界即停止。

图示：

    s = "   fly me   to   the moon  "

    ┌─────────────────────────────────────────┐
    │ 索引: 0 1 2 3 4 5 6 7 ...         28 29 │
    │ 字符:   ' ' ' ' ' ' f l y ' ' m ' ' e │
    │                          ...  m  o  o  n│
    │                                         │
    │ 指针 i 从 29 开始向左：                  │
    │  i=29 ' ' → 跳过                        │
    │  i=28 ' ' → 跳过                        │
    │  i=27 'n' → length=1                   │
    │  i=26 'o' → length=2                   │
    │  i=25 'o' → length=3                   │
    │  i=24 'm' → length=4                   │
    │  i=23 ' ' → 停止，返回 4                │
    └─────────────────────────────────────────┘

时间复杂度：O(n)，最坏情况扫描整串（去掉前后空格后必能命中单词）。
空间复杂度：O(1)，只用 i 和 length 两个变量。
*/