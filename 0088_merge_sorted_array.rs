// LeetCode 88. 合并有序数组 (Merge Sorted Array)
//
// 题目描述：
// 给你两个按非递减顺序排列的整数数组 nums1 和 nums2，另有两个整数 m 和 n ，
// 分别表示 nums1 和 nums2 中的元素数目。请你合并 nums2 到 nums1 中，
// 使合并后的数组同样按非递减顺序排列。nums1 的长度等于 m + n，
// 合并后的结果应直接存储在 nums1 中。
//
// 示例：
// 输入：nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3
// 输出：[1,2,2,3,5,6]
// 解释：需要合并 [1,2,3] 和 [2,5,6]，合并后数组为 [1,2,2,3,5,6]。

struct Solution;

impl Solution {
    pub fn merge(nums1: &mut Vec<i32>, m: i32, nums2: &mut Vec<i32>, n: i32) {
        let mut i = m - 1;
        let mut j = n - 1;
        let mut l = m + n - 1;
        while i >= 0 && j >= 0 {
            if nums2[j as usize] > nums1[i as usize] {
                nums1[l as usize] = nums2[j as usize];
                j -= 1;
            } else {
                nums1[l as usize] = nums1[i as usize];
                i -= 1;
            }
            l -= 1;
        }

        while j >= 0 {
            nums1[l as usize] = nums2[j as usize];
            j -= 1;
            l -= 1;
        }
    }
}

fn main() {
    let mut n1 = vec![1, 2, 3, 0, 0, 0];
    let mut b1 = vec![2, 5, 6];
    Solution::merge(&mut n1, 3, &mut b1, 3);
    assert_eq!(n1, vec![1, 2, 2, 3, 5, 6]);
    println!("✓ 测试1通过: [1,2,3,0,0,0] + [2,5,6] -> [1,2,2,3,5,6]");

    let mut n2 = vec![1];
    let mut b2: Vec<i32> = vec![];
    Solution::merge(&mut n2, 1, &mut b2, 0);
    assert_eq!(n2, vec![1]);
    println!("✓ 测试2通过: [1] + [] -> [1]");

    let mut n3 = vec![0];
    let mut b3 = vec![1];
    Solution::merge(&mut n3, 0, &mut b3, 1);
    assert_eq!(n3, vec![1]);
    println!("✓ 测试3通过: [0] + [1] -> [1]（nums2 整体填入）");

    let mut n4 = vec![4, 5, 6, 0, 0, 0];
    let mut b4 = vec![1, 2, 3];
    Solution::merge(&mut n4, 3, &mut b4, 3);
    assert_eq!(n4, vec![1, 2, 3, 4, 5, 6]);
    println!("✓ 测试4通过: nums1 整体大于 nums2 -> [1,2,3,4,5,6]");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 逆序双指针。若正向从前往后合并，每次写入 nums1 的元素都会覆盖掉尚未比较的
// 原值，必须借助额外空间。改为从后往前填，把最大的元素放到 nums1 末尾，末尾
// 是空的「缓冲区」，覆盖也不会丢失信息。
//
// 图示：
//
//     nums1 = [1, 2, 3, 0, 0, 0], m = 3
//     nums2 = [2, 5, 6],       n = 3
//
//     初始指针位置：
//
//     ┌─────────────────────────────────────────┐
//     │  nums1:  [1, 2, 3, 0, 0, 0]            │
//     │           ↑           ↑           ↑    │
//     │          i=2          缓冲区      l=5   │
//     │                                          │
//     │  nums2:  [2, 5, 6]                       │
//     │              ↑                          │
//     │             j=2                        │
//     └─────────────────────────────────────────┘
//
//     合并步骤：
//
//     ┌─────────────────────────────────────────┐
//     │  步骤 1: 比较 nums1[2]=3 vs nums2[2]=6 │
//     │         6 更大 → nums1[5]=6, j=1, l=4   │
//     │                                          │
//     │  步骤 2: 比较 nums1[2]=3 vs nums2[1]=5 │
//     │         5 更大 → nums1[4]=5, j=0, l=3   │
//     │                                          │
//     │  步骤 3: 比较 nums1[2]=3 vs nums2[0]=2 │
//     │         3 更大 → nums1[3]=3, i=1, l=2   │
//     │                                          │
//     │  步骤 4: 比较 nums1[1]=2 vs nums2[0]=2 │
//     │         相等取 nums2 → nums1[2]=2       │
//     │         j=-1, l=1                        │
//     │                                          │
//     │  j < 0 退出循环，nums1 已排好序         │
//     │  结果: [1, 2, 2, 3, 5, 6]              │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(m + n) — 每个元素最多被访问一次
// 空间复杂度：O(1) — 原地修改