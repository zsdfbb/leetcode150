// LeetCode 211. 添加与搜索单词 - 数据结构设计 (Design Add and Search Words Data Structure)
//
// 题目描述：
// 请你设计一个数据结构，支持添加新单词和查找字符串是否与之前添加的字符串匹配。
// 实现 WordDictionary 类：添加单词和搜索单词。
//
// 示例：
// 输入：["WordDictionary","addWord","addWord","addWord","search","search","search","search"]
//      [[],["bad"],["dad"],["mad"],["pad"],["bad"],[".ad"],["b.."]]
// 输出：[null,null,null,null,false,true,true,true]

const ALPHABET: usize = 26;

#[derive(Default)]
struct WordDictionary {
    next: [Option<Box<WordDictionary>>; ALPHABET],
    is_end: bool,
}

impl WordDictionary {
    fn new() -> Self {
        WordDictionary {
            next: std::array::from_fn(|_| None),
            is_end: false,
        }
    }

    fn add_word(&mut self, word: &str) {
        let mut node = self;
        for ch in word.bytes() {
            let idx = (ch - b'a') as usize;
            node = node.next[idx].get_or_insert_with(|| Box::new(WordDictionary::new()));
        }
        node.is_end = true;
    }

    fn search(&self, word: &str) -> bool {
        let bytes = word.as_bytes();
        Self::dfs(self, bytes, 0)
    }

    fn dfs(node: &WordDictionary, word: &[u8], pos: usize) -> bool {
        if pos == word.len() {
            return node.is_end;
        }

        let ch = word[pos];
        if ch == b'.' {
            for child in node.next.iter().flatten() {
                if Self::dfs(child, word, pos + 1) {
                    return true;
                }
            }
            return false;
        }

        let idx = (ch - b'a') as usize;
        match &node.next[idx] {
            Some(child) => Self::dfs(child, word, pos + 1),
            None => false,
        }
    }
}

fn main() {
    let mut wd = WordDictionary::new();
    wd.add_word("bad");
    wd.add_word("dad");
    wd.add_word("mad");

    assert_eq!(wd.search("pad"), false);
    println!("✓ 测试1通过");

    assert_eq!(wd.search("bad"), true);
    println!("✓ 测试2通过");

    assert_eq!(wd.search(".ad"), true);
    println!("✓ 测试3通过");

    assert_eq!(wd.search("b.."), true);
    println!("✓ 测试4通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 前缀树 + DFS。遇到 '.' 时递归搜索所有可能的子节点。
//
// 图示：
//
//     addWord("bad"), addWord("dad"), addWord("mad")
//
//     ┌─────────────────────────────────────────┐
//     │  trie = {                              │
//     │    'b': {'a': {'d': {'#': True}}},     │
//     │    'd': {'a': {'d': {'#': True}}},     │
//     │    'm': {'a': {'d': {'#': True}}},     │
//     │  }                                      │
//     │                                          │
//     │  search(".ad"):                         │
//     │  '.' 匹配 'b','d','m'                  │
//     │  'a' 都有 → 'd' 都有 → '#' 存在       │
//     │  返回 True                              │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：add O(L), search O(26^L) 最坏情况
// 空间复杂度：O(N × L)