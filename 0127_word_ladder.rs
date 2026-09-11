// LeetCode 127. 单词接龙 (Word Ladder)
//
// 题目描述：
// 给你两个单词 beginWord 和 endWord 和一个字典 wordList，返回从 beginWord 到 endWord
// 的最短转换序列中的单词数目。如果不存在这样的转换序列，返回 0。
// 转换需遵循如下规则：
//     每次转换只能改变一个字母。
//     转换过程中的中间单词必须是字典 wordList 中的单词。
// 注意：beginWord 不必是字典里的单词；endWord 必须是字典里的单词。
//
// 示例：
// 输入：beginWord = "hit", endWord = "cog",
//      wordList = ["hot","dot","dog","lot","log","cog"]
// 输出：5
// 解释：一个最短转换序列是 "hit" -> "hot" -> "dot" -> "dog" -> "cog"，返回长度 5。

use std::collections::{HashSet, VecDeque};

struct Solution;

impl Solution {
    pub fn ladder_length(begin_word: String, end_word: String, word_list: Vec<String>) -> i32 {
        let mut words: HashSet<String> = word_list.iter().cloned().collect();
        if !words.contains(&end_word) {
            return 0;
        }

        // 访问过的从集合删除，避免重复访问与还原后回环
        words.remove(&begin_word);

        let mut queue: VecDeque<(String, i32)> = VecDeque::new();
        queue.push_back((begin_word, 1));

        while let Some((word, depth)) = queue.pop_front() {
            if word == end_word {
                return depth;
            }
            let mut bytes: Vec<u8> = word.bytes().collect();
            for i in 0..bytes.len() {
                let original = bytes[i];
                for c in b'a'..=b'z' {
                    if c == original {
                        continue;
                    }
                    bytes[i] = c;
                    let next = String::from_utf8(bytes.clone()).unwrap();
                    if words.contains(&next) {
                        queue.push_back((next.clone(), depth + 1));
                        words.remove(&next); // 立即移除，防止重复入队
                    }
                }
                bytes[i] = original;
            }
        }

        0
    }
}

fn main() {
    let v = |arr: &[&str]| arr.iter().map(|s| s.to_string()).collect::<Vec<_>>();

    assert_eq!(Solution::ladder_length("hit".to_string(), "cog".to_string(), v(&["hot", "dot", "dog", "lot", "log", "cog"])), 5);
    println!("✓ 测试1通过: hit -> ... -> cog = 5");

    assert_eq!(Solution::ladder_length("hit".to_string(), "cog".to_string(), v(&["hot", "dot", "dog", "lot", "log"])), 0);
    println!("✓ 测试2通过: 字典里没有 cog，返回 0");

    assert_eq!(Solution::ladder_length("a".to_string(), "c".to_string(), v(&["a", "b", "c"])), 2);
    println!("✓ 测试3通过: a -> c = 2");

    assert_eq!(Solution::ladder_length("hot".to_string(), "dog".to_string(), v(&["hot", "dog"])), 0);
    println!("✓ 测试4通过: 一次只能改一个字母，hot 无法一步到 dog");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// BFS。把每个单词看作图中的一个节点；两节点之间有一条边，当且仅当两单词仅一个字符不同。
// 从 beginWord 出发做 BFS，第一次访问到 endWord 时的层数即为最短转换长度（包含两端）。
//
// 实现技巧：
// 对当前单词的每一位，依次尝试替换成 26 个字母；若替换后得到的新单词还在字典中，则加入队列，并立即从字典删除以避免重复。
//
// 图示：
//
//     beginWord="hit", endWord="cog"
//     wordList = ["hot","dot","dog","lot","log","cog"]
//
//     BFS 搜索树（BFS 层级 = 序列长度）：
//
//     ┌──────────────────────────────────────────┐
//     │  Level 1 (长度1): hit                    │
//     │      │                                   │
//     │  Level 2 (长度2): hot                    │
//     │    ├─ Level 3: dot ── lot                │
//     │    │              │      │               │
//     │    │           Level 4: dog              │
//     │    │                   │                │
//     │    └────────────────→ cog (长度5)        │
//     └──────────────────────────────────────────┘
//
//     逐位替换示意（从 "hit" 出发）:
//     ┌──────────────────────────────────────────┐
//     │  _it: ait bit cit ... xit yit (zit)     │
//     │  h_t: hat hbt hct ... hxt hyt hzt       │
//     │  hi_: hia hib hid hie ... hiz           │
//     │  在字典中的只有 hot，因此下一层只有 hot  │
//     └──────────────────────────────────────────┘
//
//     为何找到 endWord 就直接返回？
//     BFS 按层扩展，第一次抵达 endWord 的深度即为最短序列长度。
//
// 时间复杂度：O(L × 26 × N) — L 为单词长度，N 为字典大小
// 空间复杂度：O(N) — 字典 + 队列