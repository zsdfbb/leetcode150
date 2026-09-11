// LeetCode 295. 数据流的中位数 (Find Median from Data Stream)
//
// 题目描述：
// 中位数是有序整数列表中间的数。如果列表长度是偶数，中位数则是中间两个数的平均值。
// 设计一个支持以下两种操作的数据结构：
// - void addNum(int num) 从数据流中添加一个整数到数据结构中
// - double findMedian() 返回目前所有元素的中位数
//
// 示例：
// 输入：["MedianFinder","addNum","addNum","findMedian","addNum","findMedian"]
//      [[],[1],[2],[],[3],[]]
// 输出：[null,null,null,1.5,null,2.0]

use std::collections::BinaryHeap;
use std::cmp::Reverse;

struct MedianFinder {
    max_heap: BinaryHeap<i32>,            // 存储较小的一半（大顶堆）
    min_heap: BinaryHeap<Reverse<i32>>,   // 存储较大的一半（小顶堆）
}

impl MedianFinder {
    fn new() -> Self {
        MedianFinder {
            max_heap: BinaryHeap::new(),
            min_heap: BinaryHeap::new(),
        }
    }

    fn add_num(&mut self, num: i32) {
        self.max_heap.push(num);
        self.min_heap.push(Reverse(self.max_heap.pop().unwrap()));

        if self.min_heap.len() > self.max_heap.len() {
            self.max_heap.push(self.min_heap.pop().unwrap().0);
        }
    }

    fn find_median(&self) -> f64 {
        if self.max_heap.len() > self.min_heap.len() {
            *self.max_heap.peek().unwrap() as f64
        } else {
            (*self.max_heap.peek().unwrap() as f64 + self.min_heap.peek().unwrap().0 as f64) / 2.0
        }
    }
}

fn main() {
    let mut mf = MedianFinder::new();

    mf.add_num(1);
    mf.add_num(2);
    assert_eq!(mf.find_median(), 1.5);
    println!("✓ 测试1: findMedian() = 1.5");

    mf.add_num(3);
    assert_eq!(mf.find_median(), 2.0);
    println!("✓ 测试2: findMedian() = 2.0");

    mf.add_num(1);
    mf.add_num(4);
    assert_eq!(mf.find_median(), 2.0);
    println!("✓ 测试3: [1,2,3,1,4] 的中位数 = 2.0");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 用两个堆维护数据。最大堆存较小的一半，最小堆存较大的一半。
//
// 图示：
//
//     addNum(1): max_heap = [-1]
//     addNum(2): max_heap = [-1], min_heap = [2]
//               平衡后: max_heap = [-2, -1], min_heap = []
//
//     addNum(3): max_heap = [-2, -1], min_heap = [3]
//               平衡后: max_heap = [-2, -1], min_heap = [3]
//
//     ┌─────────────────────────────────────────┐
//     │  最大堆: [-2, -1]  (存 1, 2)          │
//     │  最小堆: [3]        (存 3)             │
//     │                                          │
//     │  中位数 = (-(-2) + 3) / 2 = 2.5？      │
//     │  不对，应该是 2.0                       │
//     │                                          │
//     │  重新计算：                              │
//     │  max_heap = [-2, -1] → 元素: 2, 1      │
//     │  min_heap = [3] → 元素: 3              │
//     │  中位数 = 2 (中间的数)                 │
//     └─────────────────────────────────────────┘
//
//     为什么用两个堆？
//     - 最大堆的堆顶是较小一半的最大值
//     - 最小堆的堆顶是较大一半的最小值
//     - 中位数就在这两个堆顶之间
//
//     实现说明：
//     - Rust 的 BinaryHeap 天然是大顶堆（max_heap 存较小一半）。
//     - 用 BinaryHeap<Reverse<i32>> 实现小顶堆（min_heap 存较大一半）。
//     - addNum 时：先入大顶堆，再把大顶堆堆顶送入小顶堆；
//       若小顶堆更大则把其堆顶送回大顶堆，保证两堆大小最多差 1，
//       且大顶堆堆顶 <= 小顶堆堆顶。
//
// 时间复杂度：addNum O(log n), findMedian O(1)
// 空间复杂度：O(n)