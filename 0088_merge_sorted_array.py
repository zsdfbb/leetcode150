"""
LeetCode 88. 合并有序数组 (Merge Sorted Array)

题目描述：
给你两个按非递减顺序排列的整数数组 nums1 和 nums2，另有两个整数 m 和 n ，
分别表示 nums1 和 nums2 中的元素数目。请你合并 nums2 到 nums1 中，
使合并后的数组同样按非递减顺序排列。nums1 的长度等于 m + n，
合并后的结果应直接存储在 nums1 中。

示例：
输入：nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3
输出：[1,2,2,3,5,6]
解释：需要合并 [1,2,3] 和 [2,5,6]，合并后数组为 [1,2,2,3,5,6]。
"""

from typing import List


class Solution:
    def merge(self, nums1: List[int], m: int, nums2: List[int], n: int) -> None:
        i = m -1
        j = n -1
        l = m + n -1
        while i>=0 and j >=0:
            if nums2[j] > nums1[i]:
                nums1[l] = nums2[j]
                j -= 1
            else:
                nums1[l] = nums1[i]
                i -= 1
            l -= 1

        while j >= 0:
            nums1[l] = nums2[j]
            j -= 1
            l -= 1

        # print(nums1)
        return

    def merge_v1(self, nums1: List[int], m: int, nums2: List[int], n: int) -> None:
        """
        不要返回任何值，直接修改 nums1 即可。
        """
        # 从后往前逆序填充 nums1，避免覆盖 nums1 中尚未处理的元素
        p1, p2, p = m - 1, n - 1, m + n - 1

        # p1 和 p2 都还有元素时，比较大小后填入 p
        while p1 >= 0 and p2 >= 0:
            if nums1[p1] > nums2[p2]:
                nums1[p] = nums1[p1]
                p1 -= 1
            else:
                nums1[p] = nums2[p2]
                p2 -= 1
            p -= 1

        # 若 nums2 还有剩余元素，依次填入 nums1 头部
        # （若 nums1 还有剩余，说明本来就是较小元素，无需处理）
        if p2 >= 0:
            nums1[:p2 + 1] = nums2[:p2 + 1]


def test():
    s = Solution()
    nums1 = [1, 2, 3, 0, 0, 0]
    s.merge(nums1, 3, [2, 5, 6], 3)
    assert nums1 == [1, 2, 2, 3, 5, 6]
    print("✓ 测试1通过: [1,2,3,0,0,0] + [2,5,6] -> [1,2,2,3,5,6]")

    nums1 = [1]
    s.merge(nums1, 1, [], 0)
    assert nums1 == [1]
    print("✓ 测试2通过: [1] + [] -> [1]")

    nums1 = [0]
    s.merge(nums1, 0, [1], 1)
    assert nums1 == [1]
    print("✓ 测试3通过: [0] + [1] -> [1]（nums2 整体填入）")

    nums1 = [4, 5, 6, 0, 0, 0]
    s.merge(nums1, 3, [1, 2, 3], 3)
    assert nums1 == [1, 2, 3, 4, 5, 6]
    print("✓ 测试4通过: nums1 整体大于 nums2 -> [1,2,3,4,5,6]")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
逆序双指针。若正向从前往后合并，每次写入 nums1 的元素都会覆盖掉尚未比较的
原值，必须借助额外空间。改为从后往前填，把最大的元素放到 nums1 末尾，末尾
是空的「缓冲区」，覆盖也不会丢失信息。

图示：

    nums1 = [1, 2, 3, 0, 0, 0], m = 3
    nums2 = [2, 5, 6],       n = 3

    初始指针位置：

    ┌─────────────────────────────────────────┐
    │  nums1:  [1, 2, 3, 0, 0, 0]            │
    │           ↑           ↑           ↑    │
    │          p1=2         缓冲区       p=5   │
    │                                          │
    │  nums2:  [2, 5, 6]                       │
    │              ↑                          │
    │             p2=2                        │
    └─────────────────────────────────────────┘

    合并步骤：

    ┌─────────────────────────────────────────┐
    │  步骤 1: 比较 nums1[2]=3 vs nums2[2]=6 │
    │         6 更大 → nums1[5]=6, p2=1, p=4  │
    │                                          │
    │  步骤 2: 比较 nums1[2]=3 vs nums2[1]=5 │
    │         5 更大 → nums1[4]=5, p2=0, p=3  │
    │                                          │
    │  步骤 3: 比较 nums1[2]=3 vs nums2[0]=2 │
    │         3 更大 → nums1[3]=3, p1=1, p=2  │
    │                                          │
    │  步骤 4: 比较 nums1[1]=2 vs nums2[0]=2 │
    │         相等取 nums2 → nums1[2]=2       │
    │         p2=-1, p=1                       │
    │                                          │
    │  p2 < 0 退出循环，nums1 已排好序        │
    │  结果: [1, 2, 2, 3, 5, 6]              │
    └─────────────────────────────────────────┘

时间复杂度：O(m + n) — 每个元素最多被访问一次
空间复杂度：O(1) — 原地修改
"""

if __name__ == "__main__":
    test()
