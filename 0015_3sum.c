/*
LeetCode 15. 三数之和 (3Sum)

题目描述：
给你一个整数数组 nums，判断是否存在三元组 [nums[i], nums[j], nums[k]]
满足 i != j、i != k 且 j != k，同时还满足 nums[i] + nums[j] + nums[k] == 0。
返回所有和为 0 且不重复的三元组。

示例：
输入: nums = [-1, 0, 1, 2, -1, -4]
输出: [[-1, -1, 2], [-1, 0, 1]]
*/
#include <stdio.h>
#include <stdlib.h>

static int cmp_int(const void *a, const void *b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    qsort(nums, (size_t)numsSize, sizeof(int), cmp_int);

    int cap = 8;
    int **res = malloc((size_t)cap * sizeof(int*));
    int *cols = malloc((size_t)cap * sizeof(int));
    int size = 0;

    for (int i = 0; i < numsSize - 2; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;

        int left = i + 1, right = numsSize - 1;
        while (left < right) {
            int total = nums[i] + nums[left] + nums[right];

            if (total == 0) {
                if (size == cap) {
                    cap *= 2;
                    res = realloc(res, (size_t)cap * sizeof(int*));
                    cols = realloc(cols, (size_t)cap * sizeof(int));
                }
                int *trip = malloc(3 * sizeof(int));
                trip[0] = nums[i];
                trip[1] = nums[left];
                trip[2] = nums[right];
                res[size] = trip;
                cols[size] = 3;
                size++;

                while (left < right && nums[left] == nums[left + 1]) left++;
                while (left < right && nums[right] == nums[right - 1]) right--;
                left++;
                right--;
            } else if (total < 0) {
                left++;
            } else {
                right--;
            }
        }
    }

    *returnSize = size;
    *returnColumnSizes = cols;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int has_triple(int **res, int size, int a, int b, int c) {
    for (int i = 0; i < size; i++) {
        if ((res[i][0] == a && res[i][1] == b && res[i][2] == c)) return 1;
    }
    return 0;
}

int main(void) {
    int *cols = NULL;
    int size = 0;

    int n1[] = {-1, 0, 1, 2, -1, -4};
    int **r = threeSum(n1, 6, &size, &cols);
    CHECK(size == 2);
    CHECK(has_triple(r, size, -1, -1, 2) && has_triple(r, size, -1, 0, 1));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试1通过: [-1,0,1,2,-1,-4] -> [[-1,-1,2],[-1,0,1]]\n");

    int n2[] = {0, 1, 1};
    r = threeSum(n2, 3, &size, &cols);
    CHECK(size == 0);
    free(r);
    free(cols);
    printf("✓ 测试2通过: [0,1,1] -> []\n");

    int n3[] = {0, 0, 0};
    r = threeSum(n3, 3, &size, &cols);
    CHECK(size == 1 && cols[0] == 3 && r[0][0] == 0 && r[0][1] == 0 && r[0][2] == 0);
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试3通过: [0,0,0] -> [[0,0,0]]\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
排序 + 固定一个数 + 双指针找另外两个数。

图示：

    nums = [-1, 0, 1, 2, -1, -4]
    排序后: [-4, -1, -1, 0, 1, 2]

    固定 i=0 (nums[i]=-4):
    ┌─────────────────────────────────────┐
    │  -4 -1 -1  0  1  2                │
    │   i  L           R                │
    │                                     │
    │  -4 + (-1) + 2 = -3 < 0, L++     │
    │  -4 + (-1) + 2 = -3 < 0, L++     │
    │  -4 + 0 + 2 = -2 < 0, L++       │
    │  -4 + 1 + 2 = -1 < 0, L++       │
    │  L > R, 结束                       │
    └─────────────────────────────────────┘

    固定 i=1 (nums[i]=-1):
    ┌─────────────────────────────────────┐
    │  -4 -1 -1  0  1  2                │
    │      i  L        R                │
    │                                     │
    │  -1 + (-1) + 2 = 0 ✓ → 记录       │
    │  -1 + 0 + 2 = 1 > 0, R--         │
    │  -1 + 0 + 1 = 0 ✓ → 记录       │
    │  L > R, 结束                       │
    └─────────────────────────────────────┘

去重技巧：
1. 外层循环：跳过相同的 nums[i]
2. 内层循环：找到答案后跳过相同的 left 和 right

时间复杂度：O(n²)
空间复杂度：O(1)（不算输出）
*/