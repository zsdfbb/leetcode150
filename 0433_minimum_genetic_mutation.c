/*
LeetCode 433. 最小基因变化 (Minimum Genetic Mutation)

题目描述：
基因序列可以表示为一条由 8 个字符组成的字符串，其中每个字符都是 'A'、'C'、'G'、'T' 之一。
假设我们需要调查从基因序列 start 变为 end 所发生的基因变化。一次基因变化意味着
该基因序列中的一个字符发生了变化。
同时，给定一个银行 bank，记载所有有效的基因变化，只有 bank 中的基因才是有效的。
请你计算从 start 到 end 最少需要多少次基因变化。如果无法完成，返回 -1。
注意：start 不必在 bank 中，但 end 必须存在于 bank 中。

示例：
输入：start = "AACCGGTT", end = "AACCGGTA", bank = ["AACCGGTA"]
输出：1

输入：start = "AACCGGTT", end = "AAACGGTA", bank = ["AACCGGTA","AACCGCTA","AAACGGTA"]
输出：2
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char gene[16];
    int steps;
} QItem;

static int idx_in_bank(const char *s, char **bank, int bankSize) {
    for (int i = 0; i < bankSize; i++)
        if (strcmp(bank[i], s) == 0) return i;
    return -1;
}

int minMutation(char *start, char *end, char **bank, int bankSize) {
    /* end 必须存在于 bank */
    if (idx_in_bank(end, bank, bankSize) < 0) return -1;

    int len = (int)strlen(start);

    /* visited[i] 表示 bank[i] 是否已入队 */
    int *visited = calloc((size_t)bankSize, sizeof(int));
    int s_in_bank = idx_in_bank(start, bank, bankSize);
    if (s_in_bank >= 0) visited[s_in_bank] = 1;

    QItem *queue = malloc(((size_t)bankSize + 1) * sizeof(QItem));
    int head = 0, tail = 0;
    strcpy(queue[tail].gene, start);
    queue[tail].steps = 0;
    tail++;

    const char genes[4] = {'A', 'C', 'G', 'T'};

    while (head < tail) {
        QItem cur = queue[head++];
        if (strcmp(cur.gene, end) == 0) {
            free(visited);
            free(queue);
            return cur.steps;
        }

        char candidate[16];
        strcpy(candidate, cur.gene);
        for (int i = 0; i < len; i++) {
            char original = candidate[i];
            for (int g = 0; g < 4; g++) {
                if (genes[g] == original) continue;
                candidate[i] = genes[g];
                /* 在 bank 中查找且未访问 */
                for (int b = 0; b < bankSize; b++) {
                    if (!visited[b] && strcmp(bank[b], candidate) == 0) {
                        visited[b] = 1;
                        strcpy(queue[tail].gene, bank[b]);
                        queue[tail].steps = cur.steps + 1;
                        tail++;
                    }
                }
                candidate[i] = original;
            }
        }
    }

    free(visited);
    free(queue);
    return -1;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *bank1[] = {"AACCGGTA"};
    CHECK(minMutation("AACCGGTT", "AACCGGTA", bank1, 1) == 1);
    printf("✓ 测试1通过: 一次变化即可\n");

    char *bank2[] = {"AACCGGTA", "AACCGCTA", "AAACGGTA"};
    CHECK(minMutation("AACCGGTT", "AAACGGTA", bank2, 3) == 2);
    printf("✓ 测试2通过: 两次变化\n");

    char *bank3[] = {"AAAACCCC", "AAACCCCC", "AACCCCCC", "ACCCCCCC", "CCCCCCCC"};
    CHECK(minMutation("AAAAACCC", "CCCCCCCC", bank3, 5) == 5);
    printf("✓ 测试3通过: 5次变化\n");

    char *bank4[] = {};
    CHECK(minMutation("AACCGGTT", "AACCGGTA", bank4, 0) == -1);
    printf("✓ 测试4通过: 字典为空且 end 不在 → -1\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
与 LC 127 单词接龙完全相同的 BFS 框架。
把每个基因序列看作图中的一个节点；两节点之间有一条边，当且仅当两序列只有一个字符不同。
从 start 出发做 BFS，第一次访问到 end 时的步数即为最小基因变化次数。

实现技巧：
基因字符只可能是 'A'/'C'/'G'/'T' 共 4 种，因此每位只需尝试 3 个其它字符，比 LC 127 的 25 个更少。
访问过的基因立即从 bank_set 移除，避免重复入队。

图示：

    start = "AACCGGTT", end = "AAACGGTA"
    bank = ["AACCGGTA","AACCGCTA","AAACGGTA"]

    BFS 搜索图：

    ┌───────────────────────────────────────────┐
    │  Level 0 (step=0): AACCGGTT               │
    │      │                                    │
    │      │ 一次变化可达的基因:                 │
    │      │   AAACGGTT  AACCAGTT  ...          │
    │      │ 在 bank 的只有 AACCGCTA             │
    │      ▼                                    │
    │  Level 1 (step=1): AACCGCTA               │
    │      │                                    │
    │      ▼                                    │
    │  Level 2 (step=2): AAACGGTA  ★ 找到 end   │
    └───────────────────────────────────────────┘

    逐位替换示意（从 "AACCGGTT" 出发）:
    ┌───────────────────────────────────────────┐
    │  _ACCGGTT: CACCGGTT GACCGGTT TACCGGTT    │
    │  A_CCGGTT: 8 个                          │
    │  ...                                      │
    │  共 8 × 3 = 24 种候选                    │
    │  其中命中 bank 的只有 AACCGCTA            │
    └───────────────────────────────────────────┘

时间复杂度：O(L × 4 × N) — L=8（基因长度），N 为 bank 大小
空间复杂度：O(N) — bank 集合 + 队列
*/