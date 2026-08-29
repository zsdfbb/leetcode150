"""
LeetCode 211. 添加与搜索单词 - 数据结构设计 (Design Add and Search Words Data Structure)

题目描述：
请你设计一个数据结构，支持添加新单词和查找字符串是否与之前添加的字符串匹配。
实现 WordDictionary 类：添加单词和搜索单词。

示例：
输入：["WordDictionary","addWord","addWord","addWord","search","search","search","search"]
     [[],["bad"],["dad"],["mad"],["pad"],["bad"],[".ad"],["b.."]]
输出：[null,null,null,null,false,true,true,true]
"""


class WordDictionary:
    def __init__(self):
        self.trie = {}

    def addWord(self, word: str) -> None:
        node = self.trie
        for char in word:
            if char not in node:
                node[char] = {}
            node = node[char]
        node['#'] = True

    def search(self, word: str) -> bool:
        def dfs(node, index):
            if index == len(word):
                return '#' in node

            char = word[index]
            if char == '.':
                for child in node.values():
                    if isinstance(child, dict) and dfs(child, index + 1):
                        return True
                return False
            else:
                if char not in node:
                    return False
                return dfs(node[char], index + 1)

        return dfs(self.trie, 0)


def test():
    wd = WordDictionary()
    wd.addWord("bad")
    wd.addWord("dad")
    wd.addWord("mad")
    assert wd.search("pad") == False
    print("✓ 测试1通过")
    assert wd.search("bad") == True
    print("✓ 测试2通过")
    assert wd.search(".ad") == True
    print("✓ 测试3通过")
    assert wd.search("b..") == True
    print("✓ 测试4通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
前缀树 + DFS。遇到 '.' 时递归搜索所有可能的子节点。

图示：

    addWord("bad"), addWord("dad"), addWord("mad")

    ┌─────────────────────────────────────────┐
    │  trie = {                              │
    │    'b': {'a': {'d': {'#': True}}},     │
    │    'd': {'a': {'d': {'#': True}}},     │
    │    'm': {'a': {'d': {'#': True}}},     │
    │  }                                      │
    │                                          │
    │  search(".ad"):                         │
    │  '.' 匹配 'b','d','m'                  │
    │  'a' 都有 → 'd' 都有 → '#' 存在       │
    │  返回 True                              │
    └─────────────────────────────────────────┘

时间复杂度：add O(L), search O(26^L) 最坏情况
空间复杂度：O(N × L)
"""

if __name__ == "__main__":
    test()
