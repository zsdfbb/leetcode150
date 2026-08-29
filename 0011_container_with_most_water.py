"""
LeetCode 11. 盛最多水的容器 (Container With Most Water)

题目描述：
给定一个长度为 n 的整数数组 height。其中 height[i] 表示第 i 条线的高度。
找出其中的两条线，使得它们与 x 轴共同构成的容器可以容纳最多的水。
返回容器可以储存的最大水量。

示例：
输入：height = [1,8,6,2,5,4,8,3,7]
输出：49
"""

from typing import List


class Solution:
    def maxArea(self, height: List[int]) -> int:
        left, right = 0, len(height) - 1
        max_water = 0

        while left < right:
            water = min(height[left], height[right]) * (right - left)
            max_water = max(max_water, water)

            if height[left] < height[right]:
                left += 1
            else:
                right -= 1

        return max_water


def test():
    s = Solution()
    assert s.maxArea([1,8,6,2,5,4,8,3,7]) == 49
    print("✓ 测试1通过")
    assert s.maxArea([1,1]) == 1
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
双指针。每次移动较短的那条线，因为移动较长的不会增加面积。

图示：

    height = [1, 8, 6, 2, 5, 4, 8, 3, 7]

    ┌─────────────────────────────────────────┐
    │  初始: left=0(1), right=8(7)          │
    │  面积 = min(1,7) × 8 = 8             │
    │                                          │
    │  left++ (1→8): 面积=min(8,7)×7=49    │
    │  right-- (7→3): 面积=min(8,3)×6=18   │
    │  ...                                    │
    │                                          │
    │  最大面积 = 49                          │
    └─────────────────────────────────────────┘

    为什么移动较短的？
    ┌─────────────────────────────────────────┐
    │  面积 = min(h[L], h[R]) × (R-L)       │
    │                                          │
    │  如果 h[L] < h[R]:                     │
    │  移动R: min不变, 宽度减小 → 面积减小  │
    │  移动L: min可能增大, 宽度减小         │
    │                                          │
    │  所以移动较短的才可能增大面积         │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()
