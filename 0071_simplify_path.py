"""
LeetCode 71. 简化路径 (Simplify Path)

题目描述：
给你一个字符串 path，表示文件的绝对路径（以 '/' 开头），请你返回简化后的路径。
路径简化规则：
1. 以 '/' 分隔目录名
2. 一个 '.' 表示当前目录，'..' 表示上级目录
3. 多个 '/' 视为一个 '/'
4. 最后返回的路径以 '/' 开头，不以 '/' 结尾

示例：
输入：path = "/home//user/.././Documents/"
输出："/home/Documents"
"""


class Solution:
    def simplifyPath(self, path: str) -> str:
        stack = []
        parts = path.split('/')

        for part in parts:
            if part == '' or part == '.':
                continue
            elif part == '..':
                if stack:
                    stack.pop()
            else:
                stack.append(part)

        return '/' + '/'.join(stack)


def test():
    s = Solution()

    # 测试1
    assert s.simplifyPath("/home//user/.././Documents/") == "/home/Documents"
    print("✓ 测试1通过")

    # 测试2
    assert s.simplifyPath("/../") == "/"
    print("✓ 测试2通过")

    # 测试3
    assert s.simplifyPath("/home/") == "/home"
    print("✓ 测试3通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
用栈处理路径。'..' 弹栈，其他有效目录名入栈。

图示：

    path = "/home//user/.././Documents/"

    split('/') = ['', 'home', '', 'user', '..', '.', 'Documents', '']

    ┌─────────────────────────────────────────┐
    │  part='' → 跳过                        │
    │  part='home' → 入栈                    │
    │  stack: ['home']                        │
    │                                          │
    │  part='' → 跳过                         │
    │  part='user' → 入栈                     │
    │  stack: ['home', 'user']               │
    │                                          │
    │  part='..' → 弹栈                       │
    │  stack: ['home']                        │
    │                                          │
    │  part='.' → 跳过                        │
    │  part='Documents' → 入栈               │
    │  stack: ['home', 'Documents']          │
    │                                          │
    │  part='' → 跳过                         │
    │                                          │
    │  结果: '/' + 'home/Documents'           │
    │       = '/home/Documents'               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()
