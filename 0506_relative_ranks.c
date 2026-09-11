/*
LeetCode 506. 相对名次 (Relative Ranks)

题目描述：
给你一个长度为 n 的数组 sport_result，其中 sport_result[i] 是第 i 位运动员的比赛成绩。
根据成绩排出名次后，返回一个长度为 n 的数组，其中第 i 位元素是第 i 位运动员的名次。
前三名的名次分别为 "Gold Medal"、"Silver Medal" 和 "Bronze Medal"。

示例：
输入：sport_result = [5,4,3,2,1]
输出：["Gold Medal","Silver Medal","Bronze Medal","4","5"]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int val;
    int idx;
} Item;

static int cmp_desc(const void *a, const void *b) {
    const Item *x = (const Item *)a;
    const Item *y = (const Item *)b;
    if (x->val != y->val) return (y->val > x->val) - (y->val < x->val);
    return (x->idx > y->idx) - (x->idx < y->idx);
}

char** findRelativeRanks(int *score, int scoreSize, int *returnSize) {
    Item *arr = malloc((size_t)(scoreSize > 0 ? scoreSize : 1) * sizeof(Item));
    for (int i = 0; i < scoreSize; i++) {
        arr[i].val = score[i];
        arr[i].idx = i;
    }
    qsort(arr, (size_t)scoreSize, sizeof(Item), cmp_desc);

    char **res = malloc((size_t)(scoreSize > 0 ? scoreSize : 1) * sizeof(char *));

    for (int rank = 0; rank < scoreSize; rank++) {
        int i = arr[rank].idx;
        int len;
        if (rank == 0) {
            len = 11; /* strlen("Gold Medal") + 1 */
            res[i] = malloc((size_t)len);
            strcpy(res[i], "Gold Medal");
        } else if (rank == 1) {
            len = 13; /* strlen("Silver Medal") + 1 */
            res[i] = malloc((size_t)len);
            strcpy(res[i], "Silver Medal");
        } else if (rank == 2) {
            len = 13; /* strlen("Bronze Medal") + 1 */
            res[i] = malloc((size_t)len);
            strcpy(res[i], "Bronze Medal");
        } else {
            char num[16];
            int n = snprintf(num, sizeof(num), "%d", rank + 1);
            res[i] = malloc((size_t)n + 1);
            strcpy(res[i], num);
        }
    }

    free(arr);
    *returnSize = scoreSize;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n;
    char **r;

    int s1[] = {5, 4, 3, 2, 1};
    r = findRelativeRanks(s1, 5, &n);
    CHECK(n == 5);
    CHECK(strcmp(r[0], "Gold Medal") == 0);
    CHECK(strcmp(r[1], "Silver Medal") == 0);
    CHECK(strcmp(r[2], "Bronze Medal") == 0);
    CHECK(strcmp(r[3], "4") == 0);
    CHECK(strcmp(r[4], "5") == 0);
    for (int i = 0; i < 5; i++) free(r[i]);
    free(r);
    printf("✓ 测试1通过\n");

    int s2[] = {10, 3, 8, 9, 4};
    r = findRelativeRanks(s2, 5, &n);
    CHECK(n == 5);
    CHECK(strcmp(r[0], "Gold Medal") == 0);
    CHECK(strcmp(r[1], "5") == 0);
    CHECK(strcmp(r[2], "Bronze Medal") == 0);
    CHECK(strcmp(r[3], "Silver Medal") == 0);
    CHECK(strcmp(r[4], "4") == 0);
    for (int i = 0; i < 5; i++) free(r[i]);
    free(r);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
排序后根据排名分配名次。

图示：

    score = [5, 4, 3, 2, 1]

    ┌─────────────────────────────────────────┐
    │  排序后: (0,5),(1,4),(2,3),(3,2),(4,1) │
    │                                          │
    │  排名1 (索引0): Gold Medal             │
    │  排名2 (索引1): Silver Medal           │
    │  排名3 (索引2): Bronze Medal           │
    │  排名4 (索引3): "4"                    │
    │  排名5 (索引4): "5"                    │
    │                                          │
    │  结果: ["Gold Medal","Silver Medal",   │
    │         "Bronze Medal","4","5"]         │
    └─────────────────────────────────────────┘

时间复杂度：O(n log n)
空间复杂度：O(n)
*/