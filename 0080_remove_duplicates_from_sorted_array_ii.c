/*
LeetCode 80. 删除有序数组中的重复项 II (Remove Duplicates from Sorted Array II)

题目描述：
给你一个升序排列的数组 nums，请你原地删除重复出现的元素，
使每个元素最多出现两次，返回删除后数组的新长度。

示例：
输入：nums = [1,1,1,2,2,3]
输出：5, nums = [1,1,2,2,3]
*/
#include <stdio.h>

int removeDuplicates(int* nums, int numsSize) {
    if (numsSize <= 2) return numsSize;

    int slow = 2;
    for (int fast = 2; fast < numsSize; fast++) {
        if (nums[fast] != nums[slow - 2]) {
            nums[slow] = nums[fast];
            slow++;
        }
    }

    return slow;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq_prefix(int *a, int k, int *e) {
    for (int i = 0; i < k; i++)
        if (a[i] != e[i]) return 0;
    return 1;
}

int main(void) {
    int n1[] = {1, 1, 1, 2, 2, 3};
    int k = removeDuplicates(n1, 6);
    CHECK(k == 5 && eq_prefix(n1, k, (int[]){1, 1, 2, 2, 3}));
    printf("✓ 测试1通过: [1,1,1,2,2,3] -> k=5, nums=[1,1,2,2,3]\n");

    int n2[] = {0, 0, 1, 1, 1, 1, 2, 3, 3};
    k = removeDuplicates(n2, 9);
    CHECK(k == 7 && eq_prefix(n2, k, (int[]){0, 0, 1, 1, 2, 3, 3}));
    printf("✓ 测试2通过: [0,0,1,1,1,1,2,3,3] -> k=7\n");

    int n3[] = {1, 1};
    k = removeDuplicates(n3, 2);
    CHECK(k == 2);
    printf("✓ 测试3通过: [1,1] -> k=2\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
快慢指针，但需要检查当前位置与慢指针前两个位置是否相同。

图示：

    nums = [1, 1, 1, 2, 2, 3]

    初始: slow=2, fast=2
    ┌──────────────────────────────┐
    │  1  1  1  2  2  3          │
    │  0  1  S  F                │
    └──────────────────────────────┘

    fast=2: nums[2]=1, nums[slow-2]=nums[0]=1
    相同！说明已经有2个1了，跳过

    fast=3: nums[3]=2, nums[slow-2]=nums[0]=1
    不同！可以保留
    ┌──────────────────────────────┐
    │  1  1  1  2  2  3          │
    │  0  1  S  F                │
    │     (slow++)               │
    │  1  1  2  2  2  3          │
    │     0  1  S  F             │
    └──────────────────────────────┘

    fast=4: nums[4]=2, nums[slow-2]=nums[1]=1
    不同！保留
    ┌──────────────────────────────┐
    │  1  1  2  2  2  3          │
    │     0  1  S  F             │
    │        (slow++)            │
    │  1  1  2  2  2  3          │
    │     0  1  2  S  F          │
    └──────────────────────────────┘

    fast=5: nums[5]=3, nums[slow-2]=nums[2]=2
    不同！保留

    结果: [1, 1, 2, 2, 3], 返回长度 5

关键判断：
如果 nums[fast] != nums[slow - 2]，说明可以保留
因为 slow-2 的位置是保留的第二个相同元素

时间复杂度：O(n)
空间复杂度：O(1)
*/