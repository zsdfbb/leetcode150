// LeetCode 4. 寻找两个正序数组的中位数 (Median of Two Sorted Arrays)
//
// 题目描述：
// 给定两个大小分别为 m 和 n 的正序（从小到大）数组 nums1 和 nums2。
// 请你找出并返回这两个正序数组的中位数。算法的时间复杂度应该为 O(log (m+n))。
//
// 示例：
// 输入：nums1 = [1,3], nums2 = [2]
// 输出：2.0

struct Solution;

impl Solution {
    pub fn find_median_sorted_arrays(nums1: Vec<i32>, nums2: Vec<i32>) -> f64 {
        let (a, b) = if nums1.len() > nums2.len() {
            (nums2, nums1)
        } else {
            (nums1, nums2)
        };
        let (m, n) = (a.len(), b.len());
        let mut left = 0;
        let mut right = m;
        let half = (m + n + 1) / 2;

        while left <= right {
            let i = (left + right) / 2;
            let j = half - i;

            let a_left  = if i > 0 { a[i - 1] } else { i32::MIN };
            let a_right = if i < m { a[i] } else { i32::MAX };
            let b_left  = if j > 0 { b[j - 1] } else { i32::MIN };
            let b_right = if j < n { b[j] } else { i32::MAX };

            if a_left <= b_right && b_left <= a_right {
                if (m + n) % 2 == 1 {
                    return a_left.max(b_left) as f64;
                } else {
                    let max_left = a_left.max(b_left);
                    let min_right = a_right.min(b_right);
                    return (max_left + min_right) as f64 / 2.0;
                }
            } else if a_left > b_right {
                right = i - 1;
            } else {
                left = i + 1;
            }
        }
        0.0
    }
}

fn main() {
    let r = Solution::find_median_sorted_arrays(vec![1, 3], vec![2]);
    assert_eq!(r, 2.0);
    println!("✓ 测试1通过");

    let r = Solution::find_median_sorted_arrays(vec![1, 2], vec![3, 4]);
    assert_eq!(r, 2.5);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 二分查找。在较短数组上二分，将数组分成左右两部分，使左半部分的最大值 ≤ 右半部分的最小值。
//
// 图示：
//
//     nums1 = [1, 3], nums2 = [2]
//
//     ┌─────────────────────────────────────────┐
//     │  总长度 3，中位数在第 2 个位置        │
//     │                                          │
//     │  分割: nums1[:1]=[1], nums1[1:]=[3]   │
//     │        nums2[:1]=[2]                   │
//     │                                          │
//     │  左半: [1, 2]  右半: [3]              │
//     │  max(左)=2, min(右)=3                 │
//     │  2 ≤ 3 ✓                               │
//     │                                          │
//     │  中位数 = max(左) = 2                  │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(log(min(m, n)))
// 空间复杂度：O(1)