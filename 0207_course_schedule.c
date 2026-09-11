/*
LeetCode 207. 课程表 (Course Schedule)

题目描述：
你这个学期必须选修 numCourses 门课程，记为 0 到 numCourses - 1。
在选修某些课程之前需要一些先修课程。先修课程按数组 prerequisites 给出，
其中 prerequisites[i] = [ai, bi] 表示如果要学习课程 ai 则必须先学习课程 bi。
请判断是否可能完成所有课程的学习。如果可以，返回 true；否则返回 false。

示例：
输入：numCourses = 2, prerequisites = [[1,0]]
输出：true
解释：学习课程 1 之前，需要完成课程 0。这是可能的。
*/
#include <stdio.h>
#include <stdlib.h>

int canFinish(int numCourses, int** prerequisites, int prerequisitesSize, int* prerequisitesColSize) {
    (void)prerequisitesColSize;

    /* 邻接表: graph[prereq] 存所有依赖它的课程 */
    int *adj_sizes = calloc((size_t)numCourses, sizeof(int));
    int *in_degree = calloc((size_t)numCourses, sizeof(int));
    for (int i = 0; i < prerequisitesSize; i++) {
        int course = prerequisites[i][0];
        int prereq = prerequisites[i][1];
        adj_sizes[prereq]++;
        in_degree[course]++;
    }

    int **graph = malloc((size_t)numCourses * sizeof(int*));
    int *idx = calloc((size_t)numCourses, sizeof(int));
    for (int i = 0; i < numCourses; i++) graph[i] = malloc((size_t)adj_sizes[i] * sizeof(int));
    for (int i = 0; i < prerequisitesSize; i++) {
        int course = prerequisites[i][0];
        int prereq = prerequisites[i][1];
        graph[prereq][idx[prereq]++] = course;
    }

    /* Kahn 算法：队列存所有入度为 0 的课程 */
    int *queue = malloc((size_t)numCourses * sizeof(int));
    int head = 0, tail = 0;
    for (int i = 0; i < numCourses; i++)
        if (in_degree[i] == 0) queue[tail++] = i;

    int taken = 0;
    while (head < tail) {
        int node = queue[head++];
        taken++;
        for (int i = 0; i < adj_sizes[node]; i++) {
            int neighbor = graph[node][i];
            if (--in_degree[neighbor] == 0) queue[tail++] = neighbor;
        }
    }

    for (int i = 0; i < numCourses; i++) free(graph[i]);
    free(graph);
    free(adj_sizes);
    free(in_degree);
    free(idx);
    free(queue);

    return taken == numCourses;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1: numCourses=2, [[1,0]] -> true */
    int p1[][2] = {{1, 0}};
    int *pp1[1] = {p1[0]};
    int col1[1] = {2};
    CHECK(canFinish(2, pp1, 1, col1) == 1);
    printf("✓ 测试1通过: 可以完成\n");

    /* 测试2: numCourses=2, [[1,0],[0,1]] -> false (有环) */
    int p2[][2] = {{1, 0}, {0, 1}};
    int *pp2[2] = {p2[0], p2[1]};
    int col2[2] = {2, 2};
    CHECK(canFinish(2, pp2, 2, col2) == 0);
    printf("✓ 测试2通过: 有环，不能完成\n");

    /* 测试3: numCourses=3, [[1,0],[2,1]] -> true */
    int p3[][2] = {{1, 0}, {2, 1}};
    int *pp3[2] = {p3[0], p3[1]};
    int col3[2] = {2, 2};
    CHECK(canFinish(3, pp3, 2, col3) == 1);
    printf("✓ 测试3通过: 可以完成\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
拓扑排序。如果能对所有课程进行拓扑排序，说明没有环，可以完成所有课程。

图示：

    numCourses = 4
    prerequisites = [[1,0],[2,0],[3,1],[3,2]]

    图：
    0 → 1 → 3
    0 → 2 → 3

    ┌─────────────────────────────────────────┐
    │  拓扑排序过程：                         │
    │                                          │
    │  in_degree: [0, 1, 1, 2]               │
    │  队列: [0] (in_degree=0)               │
    │                                          │
    │  处理 0: 移除 0→1, 0→2                 │
    │  in_degree: [0, 0, 0, 2]               │
    │  队列: [1, 2]                           │
    │                                          │
    │  处理 1: 移除 1→3                       │
    │  in_degree: [0, 0, 0, 1]               │
    │  队列: [2]                              │
    │                                          │
    │  处理 2: 移除 2→3                       │
    │  in_degree: [0, 0, 0, 0]               │
    │  队列: [3]                              │
    │                                          │
    │  处理 3:                                 │
    │  taken = 4 = numCourses → True         │
    └─────────────────────────────────────────┘

时间复杂度：O(V + E)
空间复杂度：O(V + E)
*/