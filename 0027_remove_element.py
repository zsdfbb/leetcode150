"""
LeetCode 27. 移除元素 (Remove Element)

题目描述：
给你一个数组 nums 和一个值 val，你需要原地移除所有数值等于 val 的元素，
并且不能使用额外的数组空间。返回移除后数组的新长度。

示例：
输入：nums = [3,2,2,3], val = 3
输出：2, nums = [2,2]
"""

from typing import List


class Solution:
    def removeElement(self, nums: List[int], val: int) -> int:
        slow = 0
        for fast in range(len(nums)):
            if nums[fast] != val:
                nums[slow] = nums[fast]
                slow += 1
        return slow


def test():
    s = Solution()

    # 测试1
    nums = [3, 2, 2, 3]
    k = s.removeElement(nums, 3)
    assert k == 2
    assert sorted(nums[:k]) == [2, 2]
    print("✓ 测试1通过: nums=[3,2,2,3], val=3 -> k=2")

    # 测试2
    nums = [0, 1, 2, 2, 3, 0, 4, 2]
    k = s.removeElement(nums, 2)
    assert k == 5
    assert sorted(nums[:k]) == [0, 0, 1, 3, 4]
    print("✓ 测试2通过: nums=[0,1,2,2,3,0,4,2], val=2 -> k=5")

    # 测试3：全部移除
    nums = [1, 1, 1]
    k = s.removeElement(nums, 1)
    assert k == 0
    print("✓ 测试3通过: nums=[1,1,1], val=1 -> k=0")

    # 测试4：没有需要移除的
    nums = [1, 2, 3]
    k = s.removeElement(nums, 4)
    assert k == 3
    print("✓ 测试4通过: nums=[1,2,3], val=4 -> k=3")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
使用快慢指针。快指针遍历原数组，慢指针指向下一个要填充的位置。

图示：

    nums = [3, 2, 2, 3], val = 3

    步骤1: fast=0, nums[0]=3 == val，跳过
    ┌──────────────────────┐
    │  3  2  2  3         │
    │  ↑                  │
    │  F                  │
    │  S                  │
    └──────────────────────┘

    步骤2: fast=1, nums[1]=2 != val，保留
    ┌──────────────────────┐
    │  3  2  2  3         │
    │     ↑               │
    │     F               │
    │  ↑  ← 复制          │
    │  S                  │
    └──────────────────────┘
    nums[0] = nums[1] = 2

    步骤3: fast=2, nums[2]=2 != val，保留
    ┌──────────────────────┐
    │  2  2  2  3         │
    │        ↑            │
    │        F            │
    │     ↑  ← 复制       │
    │     S               │
    └──────────────────────┘
    nums[1] = nums[2] = 2

    步骤4: fast=3, nums[3]=3 == val，跳过
    ┌──────────────────────┐
    │  2  2  2  3         │
    │           ↑         │
    │           F         │
    │     S (结束)        │
    └──────────────────────┘

    结果: [2, 2, ...], 返回长度 2

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
