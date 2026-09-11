/*
LeetCode 210. 课程表 II (Course Schedule II)

题目描述：
你这个学期必须选修 numCourses 门课程，记为 0 到 numCourses - 1。
在选修某些课程之前需要一些先修课程。请返回你为了学完所有课程所安排的学习顺序。
如果不可能完成所有课程，返回空数组。

示例：
输入：numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
输出：[0,1,2,3]
*/
#include <stdio.h>
#include <stdlib.h>

int* findOrder(int numCourses, int** prerequisites, int prerequisitesSize, int* prerequisitesColSize, int* returnSize) {
    (void)prerequisitesColSize;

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

    int *order = malloc((size_t)numCourses * sizeof(int));
    int *queue = malloc((size_t)numCourses * sizeof(int));
    int head = 0, tail = 0;
    for (int i = 0; i < numCourses; i++)
        if (in_degree[i] == 0) queue[tail++] = i;

    int cnt = 0;
    while (head < tail) {
        int node = queue[head++];
        order[cnt++] = node;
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

    if (cnt == numCourses) {
        *returnSize = numCourses;
        return order;
    }
    *returnSize = 0;
    free(order);
    return NULL;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

int main(void) {
    int size;
    int *r;

    /* 测试1: numCourses=4, [[1,0],[2,0],[3,1],[3,2]] -> 长度为4的某个合法顺序 */
    int p1[][2] = {{1, 0}, {2, 0}, {3, 1}, {3, 2}};
    int *pp1[4] = {p1[0], p1[1], p1[2], p1[3]};
    int col1[4] = {2, 2, 2, 2};
    r = findOrder(4, pp1, 4, col1, &size);
    CHECK(size == 4);
    free(r);
    printf("✓ 测试1通过\n");

    /* 测试2: numCourses=1, [] -> [0] */
    r = findOrder(1, NULL, 0, NULL, &size);
    CHECK(size == 1 && eq(r, (int[]){0}, 1));
    free(r);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

拓扑排序，BFS版本。返回课程学习顺序。
*/