// LeetCode 380. O(1) 时间插入、删除和获取随机元素 (Insert Delete GetRandom O(1))
//
// 题目描述：
// 实现 RandomizedSet 类：
// - RandomizedSet() 初始化 RandomizedSet 对象。
// - bool insert(int val) 当元素 val 不存在时，向集合中插入该项，并返回 true；
//   否则，返回 false。
// - bool remove(int val) 当元素 val 存在时，从集合中移除该项，并返回 true；
//   否则，返回 false。
// - int getRandom() 随机返回现有集合中的一项（调用此方法时集合至少存在一个元素）。
//   每个元素被返回的概率应该与其在集合中的权重严格一致。
//
// 示例：
// 输入：["RandomizedSet", "insert", "remove", "insert", "getRandom", "remove", "insert", "getRandom"]
//      [[], [1], [2], [2], [], [1], [2], []]
// 输出：[null, true, false, false, 1, true, false, 2]

use std::collections::HashMap;

struct RandomizedSet {
    // data 存储所有值，用于 O(1) 按下标取随机数
    data: Vec<i32>,
    // val -> 在 data 中的索引，用于 O(1) 定位和删除
    idx: HashMap<i32, usize>,
    // 简单的 LCG 伪随机数生成器（不引入外部 rand 依赖）
    seed: u64,
}

impl RandomizedSet {
    fn new() -> Self {
        RandomizedSet {
            data: Vec::new(),
            idx: HashMap::new(),
            seed: 0x9E3779B97F4A7C15,
        }
    }

    fn insert(&mut self, val: i32) -> bool {
        if self.idx.contains_key(&val) {
            return false;
        }
        self.idx.insert(val, self.data.len());
        self.data.push(val);
        true
    }

    fn remove(&mut self, val: i32) -> bool {
        if let Some(i) = self.idx.get(&val).copied() {
            let last = self.data[self.data.len() - 1];
            self.data[i] = last;
            // 注意顺序要与 Python 一致: 先 insert(last, i) 再 remove(val)。
            // 若 val 恰好就是末尾元素 (last == val)，insert 会把它重新放回映射，
            // 随后的 remove(&val) 再真正删除它，避免映射残留但 data 为空。
            self.idx.insert(last, i);
            self.data.pop();
            self.idx.remove(&val);
            true
        } else {
            false
        }
    }

    fn get_random(&mut self) -> i32 {
        self.seed = self
            .seed
            .wrapping_mul(6364136223846793005)
            .wrapping_add(1442695040888963407);
        let i = (self.seed as usize) % self.data.len();
        self.data[i]
    }
}

fn main() {
    let mut rs = RandomizedSet::new();

    assert!(rs.insert(1));
    println!("✓ 测试1通过: insert(1) -> True");

    assert!(!rs.remove(2));
    println!("✓ 测试2通过: remove(2) -> False（不存在）");

    assert!(rs.insert(2));
    println!("✓ 测试3通过: insert(2) -> True");

    let v = rs.get_random();
    assert!(v == 1 || v == 2);
    println!("✓ 测试4通过: getRandom() -> {}（属于集合）", v);

    assert!(rs.remove(1));
    println!("✓ 测试5通过: remove(1) -> True");

    assert!(!rs.insert(2));
    println!("✓ 测试6通过: insert(2) -> False（已存在）");

    assert_eq!(rs.get_random(), 2);
    println!("✓ 测试7通过: getRandom() -> 2（集合中唯一元素）");

    // 压力测试：大量插入/删除后状态一致
    for i in 0..100 {
        assert!(rs.insert(i + 10));
    }
    for i in 0..100 {
        assert!(rs.remove(i + 10));
    }
    assert!(rs.remove(2));
    assert!(!rs.remove(2));
    println!("✓ 测试8通过: 压力测试删除后状态一致");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 哈希表 + 列表。哈希表 val -> idx 提供 O(1) 的查找/定位，列表 data 提供 O(1)
// 的随机访问。删除时不是真的把元素从列表中移走（那样是 O(n)），而是把待删
// 元素与末尾元素交换，再 pop 末尾，这样删除也是 O(1)。
//
// 图示：
//
//     假设当前 data = [10, 30, 20, 40], idx = {10:0, 30:1, 20:2, 40:3}
//     现在要 remove(30)：
//
//     ┌─────────────────────────────────────────┐
//     │  步骤 1: 找到 30 的下标 i = 1          │
//     │                                          │
//     │  data:  [10, 30, 20, 40]                │
//     │              ↑               ↑           │
//     │             i=1             last=40      │
//     │                                          │
//     │  步骤 2: 把 last 挪到 i 处              │
//     │                                          │
//     │  data:  [10, 40, 20, 40]                │
//     │              ↑               ↑           │
//     │             i=1             待 pop       │
//     │                                          │
//     │  步骤 3: 更新 idx[40] = 1              │
//     │                                          │
//     │  idx = {10:0, 40:1, 20:2}              │
//     │                                          │
//     │  步骤 4: pop 末尾 + 删除 idx[30]        │
//     │                                          │
//     │  data:  [10, 40, 20]                    │
//     │  idx  = {10:0, 40:1, 20:2}             │
//     └─────────────────────────────────────────┘
//
//     三种操作复杂度：
//
//     ┌─────────────────────────────────────────┐
//     │  insert(val)  : idx 查重 + append       │
//     │                : O(1)                    │
//     │                                          │
//     │  remove(val)  : idx 定位 + 交换 + pop   │
//     │                : O(1)                    │
//     │                                          │
//     │  getRandom()  : 随机选 data 下标        │
//     │                : O(1)                    │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：insert / remove / getRandom 均为 O(1)
// 空间复杂度：O(n) — 哈希表与列表各存一份