/*
LeetCode 205. 同构字符串 (Isomorphic Strings)

题目描述：
给定两个字符串 s 和 t，判断它们是否是同构的。
如果 s 中的字符可以被替换得到 t，则两个字符串是同构的。

示例：
输入: s = "egg", t = "add"
输出: true
*/
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

bool isIsomorphic(char* s, char* t) {
    if (strlen(s) != strlen(t)) return false;

    int s_to_t[256], t_to_s[256];
    for (int i = 0; i < 256; i++) { s_to_t[i] = -1; t_to_s[i] = -1; }

    for (int i = 0; s[i] != '\0'; i++) {
        unsigned char c1 = (unsigned char)s[i];
        unsigned char c2 = (unsigned char)t[i];

        if (s_to_t[c1] == -1) s_to_t[c1] = (int)c2;
        else if (s_to_t[c1] != (int)c2) return false;

        if (t_to_s[c2] == -1) t_to_s[c2] = (int)c1;
        else if (t_to_s[c2] != (int)c1) return false;
    }
    return true;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1 */
    CHECK(isIsomorphic("egg", "add") == true);
    printf("✓ 测试1通过: \"egg\" 和 \"add\" 同构\n");

    /* 测试2 */
    CHECK(isIsomorphic("foo", "bar") == false);
    printf("✓ 测试2通过: \"foo\" 和 \"bar\" 不同构\n");

    /* 测试3 */
    CHECK(isIsomorphic("paper", "title") == true);
    printf("✓ 测试3通过: \"paper\" 和 \"title\" 同构\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
双向映射。s→t 和 t→s 的映射必须一致。

图示：

    s = "egg", t = "add"

    ┌─────────────────────────────┐
    │  s: e → g → g              │
    │  t: a → d → d              │
    │                             │
    │  s_to_t: e→a, g→d          │
    │  t_to_s: a→e, d→g          │
    │                             │
    │  映射一致 ✓                 │
    └─────────────────────────────┘

    s = "foo", t = "bar"

    ┌─────────────────────────────┐
    │  s: f → o → o              │
    │  t: b → a → r              │
    │                             │
    │  s_to_t: f→b, o→a          │
    │  然后 o→r，但之前 o→a      │
    │  冲突！ ✗                   │
    └─────────────────────────────┘

为什么需要双向映射？
- 只检查 s→t：会把 "ab" 和 "aa" 判为同构（都是 a→a）
- 必须确保 t→s 也是一对一映射

时间复杂度：O(n)
空间复杂度：O(1)
*/