/*
LeetCode 71. 简化路径 (Simplify Path)

题目描述：
给你一个字符串 path，表示文件的绝对路径（以 '/' 开头），请你返回简化后的路径。
路径简化规则：
1. 以 '/' 分隔目录名
2. 一个 '.' 表示当前目录，'..' 表示上级目录
3. 多个 '/' 视为一个 '/'
4. 最后返回的路径以 '/' 开头，不以 '/' 结尾

示例：
输入：path = "/home//user/.././Documents/"
输出："/home/Documents"
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* simplifyPath(char* path) {
    int n = (int)strlen(path);
    char **stack = malloc(((size_t)n + 1) * sizeof(char*));
    int top = 0;

    /* 以 '/' 为分隔符切分路径段 */
    int i = 0;
    while (path[i] != '\0') {
        if (path[i] == '/') { i++; continue; }
        int start = i;
        while (path[i] != '\0' && path[i] != '/') i++;
        int len = i - start;

        if (len == 1 && path[start] == '.') continue;        /* 当前目录，跳过 */
        if (len == 2 && path[start] == '.' && path[start + 1] == '.') {
            if (top > 0) top--;                              /* 上级目录，弹栈 */
            continue;
        }
        char *seg = malloc((size_t)len + 1);
        memcpy(seg, path + start, (size_t)len);
        seg[len] = '\0';
        stack[top++] = seg;                                  /* 有效目录名入栈 */
    }

    int total = 1; /* 开头的 '/' */
    for (int k = 0; k < top; k++) total += (int)strlen(stack[k]) + 1;
    char *res = malloc((size_t)total + 1);
    int pos = 0;
    res[pos++] = '/';
    for (int k = 0; k < top; k++) {
        int l = (int)strlen(stack[k]);
        memcpy(res + pos, stack[k], (size_t)l);
        pos += l;
        res[pos++] = '/';
    }
    if (top > 0) pos--; /* 去掉末尾多余的 '/'，换成交给 '\0' */
    res[pos] = '\0';

    for (int k = 0; k < top; k++) free(stack[k]);
    free(stack);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *r = simplifyPath("/home//user/.././Documents/");
    CHECK(strcmp(r, "/home/Documents") == 0);
    free(r);
    printf("✓ 测试1通过\n");

    r = simplifyPath("/../");
    CHECK(strcmp(r, "/") == 0);
    free(r);
    printf("✓ 测试2通过\n");

    r = simplifyPath("/home/");
    CHECK(strcmp(r, "/home") == 0);
    free(r);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
用栈处理路径。'..' 弹栈，其他有效目录名入栈。

图示：

    path = "/home//user/.././Documents/"

    split('/') = ['', 'home', '', 'user', '..', '.', 'Documents', '']

    ┌─────────────────────────────────────────┐
    │  part='' → 跳过                        │
    │  part='home' → 入栈                    │
    │  stack: ['home']                        │
    │                                          │
    │  part='' → 跳过                         │
    │  part='user' → 入栈                     │
    │  stack: ['home', 'user']               │
    │                                          │
    │  part='..' → 弹栈                       │
    │  stack: ['home']                        │
    │                                          │
    │  part='.' → 跳过                        │
    │  part='Documents' → 入栈               │
    │  stack: ['home', 'Documents']          │
    │                                          │
    │  part='' → 跳过                         │
    │                                          │
    │  结果: '/' + 'home/Documents'           │
    │       = '/home/Documents'               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/