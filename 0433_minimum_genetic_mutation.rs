// LeetCode 433. 最小基因变化 (Minimum Genetic Mutation)
//
// 题目描述：
// 基因序列可以表示为一条由 8 个字符组成的字符串，其中每个字符都是 'A'、'C'、'G'、'T' 之一。
// 假设我们需要调查从基因序列 start 变为 end 所发生的基因变化。一次基因变化意味着
// 该基因序列中的一个字符发生了变化。
// 同时，给定一个银行 bank，记载所有有效的基因变化，只有 bank 中的基因才是有效的。
// 请你计算从 start 到 end 最少需要多少次基因变化。如果无法完成，返回 -1。
// 注意：start 不必在 bank 中，但 end 必须存在于 bank 中。
//
// 示例：
// 输入：start = "AACCGGTT", end = "AACCGGTA", bank = ["AACCGGTA"]
// 输出：1
//
// 输入：start = "AACCGGTT", end = "AAACGGTA", bank = ["AACCGGTA","AACCGCTA","AAACGGTA"]
// 输出：2

use std::collections::{HashSet, VecDeque};

struct Solution;

impl Solution {
    pub fn min_mutation(start: String, end: String, bank: Vec<String>) -> i32 {
        let mut bank_set: HashSet<String> = bank.into_iter().collect();
        if !bank_set.contains(&end) {
            return -1;
        }

        let genes = ['A', 'C', 'G', 'T'];
        let mut queue = VecDeque::new();
        queue.push_back((start.clone(), 0));
        bank_set.remove(&start);

        while let Some((gene, steps)) = queue.pop_front() {
            if gene == end {
                return steps;
            }
            let mut chars: Vec<char> = gene.chars().collect();
            for i in 0..chars.len() {
                let original = chars[i];
                for g in genes {
                    if g == original {
                        continue;
                    }
                    chars[i] = g;
                    let nxt: String = chars.iter().collect();
                    if bank_set.contains(&nxt) {
                        queue.push_back((nxt.clone(), steps + 1));
                        bank_set.remove(&nxt);
                    }
                }
                chars[i] = original;
            }
        }

        -1
    }
}

fn main() {
    let bank = |v: &[&str]| v.iter().map(|s| s.to_string()).collect::<Vec<_>>();

    assert_eq!(
        Solution::min_mutation("AACCGGTT".to_string(), "AACCGGTA".to_string(), bank(&["AACCGGTA"])),
        1
    );
    println!("✓ 测试1通过: 一次变化即可");

    assert_eq!(
        Solution::min_mutation(
            "AACCGGTT".to_string(),
            "AAACGGTA".to_string(),
            bank(&["AACCGGTA", "AACCGCTA", "AAACGGTA"])
        ),
        2
    );
    println!("✓ 测试2通过: 两次变化");

    assert_eq!(
        Solution::min_mutation(
            "AAAAACCC".to_string(),
            "CCCCCCCC".to_string(),
            bank(&["AAAACCCC", "AAACCCCC", "AACCCCCC", "ACCCCCCC", "CCCCCCCC"])
        ),
        5
    );
    println!("✓ 测试3通过: 5次变化");

    assert_eq!(
        Solution::min_mutation("AACCGGTT".to_string(), "AACCGGTA".to_string(), bank(&[])),
        -1
    );
    println!("✓ 测试4通过: 字典为空且 end 不在 → -1");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 与 LC 127 单词接龙完全相同的 BFS 框架。
// 把每个基因序列看作图中的一个节点；两节点之间有一条边，当且仅当两序列只有一个字符不同。
// 从 start 出发做 BFS，第一次访问到 end 时的步数即为最小基因变化次数。
//
// 实现技巧：
// 基因字符只可能是 'A'/'C'/'G'/'T' 共 4 种，因此每位只需尝试 3 个其它字符，比 LC 127 的 25 个更少。
// 访问过的基因立即从 bank_set 移除，避免重复入队。
//
// 图示：
//
//     start = "AACCGGTT", end = "AAACGGTA"
//     bank = ["AACCGGTA","AACCGCTA","AAACGGTA"]
//
//     BFS 搜索图：
//
//     ┌───────────────────────────────────────────┐
//     │  Level 0 (step=0): AACCGGTT               │
//     │      │                                    │
//     │      │ 一次变化可达的基因:                 │
//     │      │   AAACGGTT  AACCAGTT  ...          │
//     │      │ 在 bank 的只有 AACCGCTA             │
//     │      ▼                                    │
//     │  Level 1 (step=1): AACCGCTA               │
//     │      │                                    │
//     │      ▼                                    │
//     │  Level 2 (step=2): AAACGGTA  ★ 找到 end   │
//     └───────────────────────────────────────────┘
//
//     逐位替换示意（从 "AACCGGTT" 出发）:
//     ┌───────────────────────────────────────────┐
//     │  _ACCGGTT: CACCGGTT GACCGGTT TACCGGTT    │
//     │  A_CCGGTT: 8 个                          │
//     │  ...                                      │
//     │  共 8 × 3 = 24 种候选                    │
//     │  其中命中 bank 的只有 AACCGCTA            │
//     └───────────────────────────────────────────┘
//
// 时间复杂度：O(L × 4 × N) — L=8（基因长度），N 为 bank 大小
// 空间复杂度：O(N) — bank 集合 + 队列