/*
LeetCode 394. 字符串解码 (Decode String)

题目描述：
给定一个经过编码的字符串，返回它解码后的字符串。
编码规则：k[encoded_string]，表示其中的 encoded_string 正好重复 k 次。

示例：
输入: s = "3[a2[c]]"
输出: "accaccacc"
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 可增长字符串缓冲 */
typedef struct {
    char *data;
    int len;
    int cap;
} StrBuf;

static void sb_push(StrBuf *b, char c) {
    if (b->len == b->cap) {
        b->cap = (b->cap == 0 ? 16 : b->cap * 2);
        b->data = realloc(b->data, (size_t)b->cap);
    }
    b->data[b->len++] = c;
}

static void sb_append(StrBuf *b, const char *s, int n) {
    for (int i = 0; i < n; i++) sb_push(b, s[i]);
}

/* 栈帧: '[' 之前的字符串前缀 + 重复次数 */
typedef struct {
    char *prev;
    int prev_len;
    int count;
} Frame;

char* decodeString(char* s) {
    StrBuf cur = {NULL, 0, 0};
    Frame *stack = malloc(16 * sizeof(Frame));
    int fsize = 0, fcap = 16;
    int num = 0;

    for (int i = 0; s[i]; i++) {
        char c = s[i];
        if (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');          /* 处理多位数字 */
        } else if (c == '[') {
            if (fsize == fcap) {
                fcap *= 2;
                stack = realloc(stack, (size_t)fcap * sizeof(Frame));
            }
            Frame f;
            f.prev = malloc((size_t)cur.len + 1);
            memcpy(f.prev, cur.data, (size_t)cur.len);
            f.prev_len = cur.len;
            f.count = num;
            stack[fsize++] = f;
            cur.len = 0;                          /* 清空当前缓冲，开始新的一层 */
            num = 0;
        } else if (c == ']') {
            Frame f = stack[--fsize];
            /* 结果 = f.prev + cur 重复 f.count 次 */
            StrBuf tmp = {NULL, 0, 0};
            sb_append(&tmp, f.prev, f.prev_len);
            for (int t = 0; t < f.count; t++) sb_append(&tmp, cur.data, cur.len);
            free(cur.data);
            cur = tmp;
            free(f.prev);
        } else {
            sb_push(&cur, c);
        }
    }

    char *res = malloc((size_t)cur.len + 1);
    memcpy(res, cur.data, (size_t)cur.len);
    res[cur.len] = '\0';
    free(cur.data);
    free(stack);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *r;

    r = decodeString("3[a2[c]]");
    CHECK(strcmp(r, "accaccacc") == 0);
    free(r);
    printf("✓ 测试1通过\n");

    r = decodeString("2[abc]3[cd]ef");
    CHECK(strcmp(r, "abcabccdcdcdef") == 0);
    free(r);
    printf("✓ 测试2通过\n");

    r = decodeString("100[leetcode]");
    /* 该串长度为 8*100 = 800，抽样检查开头与长度 */
    CHECK(strlen(r) == 800);
    CHECK(strncmp(r, "leetcodeleetcode", 16) == 0);
    free(r);
    printf("✓ 测试3通过: 多位数 100 次重复\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
用栈保存嵌套的字符串和数字。

图示：

    s = "3[a2[c]]"

    ┌─────────────────────────────────────────┐
    │  遇到 '3': num=3                       │
    │  遇到 '[': push ("", 3), 清空         │
    │  遇到 'a': current_str="a"            │
    │  遇到 '2': num=2                       │
    │  遇到 '[': push ("a", 2), 清空        │
    │  遇到 'c': current_str="c"            │
    │  遇到 ']': pop ("a", 2)               │
    │          current_str = "a" + "c"*2 = "acc"│
    │  遇到 ']': pop ("", 3)                │
    │          current_str = "" + "acc"*3    │
    │          = "accaccacc"                 │
    │                                          │
    │  结果: "accaccacc"                     │
    └─────────────────────────────────────────┘

时间复杂度：O(n × maxK^d)，d是嵌套深度
空间复杂度：O(n)
*/