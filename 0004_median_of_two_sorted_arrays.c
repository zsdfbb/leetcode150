/*
LeetCode 4. 寻找两个正序数组的中位数 (Median of Two Sorted Arrays)

题目描述：
给定两个大小分别为 m 和 n 的正序（从小到大）数组 nums1 和 nums2。
请你找出并返回这两个正序数组的中位数。算法的时间复杂度应该为 O(log (m+n))。

示例：
输入: nums1 = [1,3], nums2 = [2]
输出: 2.0
*/
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size) {
    if (nums1Size > nums2Size) {
        int *tmp = nums1; nums1 = nums2; nums2 = tmp;
        int t = nums1Size; nums1Size = nums2Size; nums2Size = t;
    }

    int m = nums1Size, n = nums2Size;
    int left = 0, right = m;
    int half = (m + n + 1) / 2;

    while (left <= right) {
        int i = (left + right) / 2;
        int j = half - i;

        int a_left  = (i > 0) ? nums1[i - 1] : INT_MIN;
        int a_right = (i < m) ? nums1[i]     : INT_MAX;
        int b_left  = (j > 0) ? nums2[j - 1] : INT_MIN;
        int b_right = (j < n) ? nums2[j]     : INT_MAX;

        if (a_left <= b_right && b_left <= a_right) {
            if ((m + n) % 2 == 1) {
                return (double)(a_left > b_left ? a_left : b_left);
            } else {
                int max_left  = a_left > b_left ? a_left : b_left;
                int min_right = a_right < b_right ? a_right : b_right;
                return (max_left + min_right) / 2.0;
            }
        } else if (a_left > b_right) {
            right = i - 1;
        } else {
            left = i + 1;
        }
    }
    return 0.0;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    double r;

    int n1[] = {1, 3};
    int n2[] = {2};
    r = findMedianSortedArrays(n1, 2, n2, 1);
    CHECK(r == 2.0);
    printf("✓ 测试1通过\n");

    int n3[] = {1, 2};
    int n4[] = {3, 4};
    r = findMedianSortedArrays(n3, 2, n4, 2);
    CHECK(r == 2.5);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
二分查找。在较短数组上二分，将数组分成左右两部分，使左半部分的最大值 ≤ 右半部分的最小值。

图示：

    nums1 = [1, 3], nums2 = [2]

    ┌─────────────────────────────────────────┐
    │  总长度 3，中位数在第 2 个位置        │
    │                                          │
    │  分割: nums1[:1]=[1], nums1[1:]=[3]   │
    │        nums2[:1]=[2]                   │
    │                                          │
    │  左半: [1, 2]  右半: [3]              │
    │  max(左)=2, min(右)=3                 │
    │  2 ≤ 3 ✓                               │
    │                                          │
    │  中位数 = max(左) = 2                  │
    └─────────────────────────────────────────┘

时间复杂度：O(log(min(m, n)))
空间复杂度：O(1)
*/