// LeetCode 146. LRU 缓存 (LRU Cache)
//
// 题目描述：
// 请你设计并实现一个满足 LRU (最近最少使用) 缓存约束的数据结构。
// 实现 LRUCache 类：get 和 put 操作。
//
// 示例：
// 输入：["LRUCache","put","put","get","put","get"]
//      [[2],[1,1],[2,2],[1],[3,3],[2]]
// 输出：[null,null,null,1,null,-1]

use std::collections::HashMap;
use std::collections::VecDeque;

struct LRUCache {
    cap: usize,
    // key -> (value, 最近访问序号), 序号单调递增用于识别队列中的过期条目
    map: HashMap<i32, (i32, u64)>,
    queue: VecDeque<(i32, u64)>,
    seq: u64,
}

impl LRUCache {
    fn new(capacity: i32) -> Self {
        LRUCache { cap: capacity as usize, map: HashMap::new(), queue: VecDeque::new(), seq: 0 }
    }

    fn get(&mut self, key: i32) -> i32 {
        if let Some(&(value, _)) = self.map.get(&key) {
            self.seq += 1;
            let s = self.seq;
            self.map.insert(key, (value, s));
            self.queue.push_back((key, s));
            value
        } else {
            -1
        }
    }

    fn put(&mut self, key: i32, value: i32) {
        self.seq += 1;
        let s = self.seq;
        self.map.insert(key, (value, s));
        self.queue.push_back((key, s));

        if self.map.len() > self.cap {
            // 惰性删除：弹出队首, 直到弹出真正仍在 map 中的最近最少使用条目
            while let Some((old_key, old_seq)) = self.queue.pop_front() {
                if let Some(&(_, cur_seq)) = self.map.get(&old_key) {
                    if cur_seq == old_seq {
                        self.map.remove(&old_key);
                        break;
                    }
                }
            }
        }
    }
}

fn main() {
    let mut lru = LRUCache::new(2);
    lru.put(1, 1);
    lru.put(2, 2);
    assert_eq!(lru.get(1), 1);
    println!("✓ 测试1通过: get(1) == 1");

    lru.put(3, 3);
    assert_eq!(lru.get(2), -1);
    println!("✓ 测试2通过: put(3,3) 后 get(2) == -1");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// OrderedDict 维护插入顺序，move_to_end 实现 O(1) 的访问更新。
// (Rust 版: HashMap 存值 + VecDeque 记录访问顺序, 配合单调递增序号做惰性剔除
//  LRU 条目, 每个 key 的过期队列条目在弹出时根据序号判断是否仍有效。)
//
// 图示：
//
//     ┌─────────────────────────────────────────┐
//     │  put(1,1): 缓存 [1]                    │
//     │  put(2,2): 缓存 [1, 2]                 │
//     │  get(1): 访问1, 缓存 [2, 1]           │
//     │  put(3,3): 超容量, 删除2, 缓存 [1, 3] │
//     │  get(2): 返回 -1 (已删除)              │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(1)（均摊）
// 空间复杂度：O(capacity)