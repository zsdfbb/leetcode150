"""
LeetCode 52. N皇后 II (N-Queens II)

题目描述：
n 皇后问题研究的是如何将 n 个皇后放置在 n×n 的棋盘上，并且使皇后彼此之间不能相互攻击。
给你一个整数 n ，返回 n 皇后问题不同解决方案的数量。

示例：
输入：n = 4
输出：2
解释：存在两种不同的解法。

输入：n = 1
输出：1
"""

from typing import List


class Solution:
    def totalNQueens(self, n: int) -> int:
        # 用三个集合记录已被占用的列、主对角线、副对角线
        cols = set()
        diag1 = set()  # 主对角线 r - c
        diag2 = set()  # 副对角线 r + c
        self.count = 0

        def backtrack(row: int):
            if row == n:
                self.count += 1
                return
            for col in range(n):
                if col in cols or (row - col) in diag1 or (row + col) in diag2:
                    continue
                # 放置皇后
                cols.add(col)
                diag1.add(row - col)
                diag2.add(row + col)
                backtrack(row + 1)
                # 撤销
                cols.remove(col)
                diag1.remove(row - col)
                diag2.remove(row + col)

        backtrack(0)
        return self.count


def test():
    s = Solution()
    assert s.totalNQueens(1) == 1
    print("✓ 测试1通过: n=1, 1种解")
    assert s.totalNQueens(4) == 2
    print("✓ 测试2通过: n=4, 2种解")
    assert s.totalNQueens(5) == 10
    print("✓ 测试3通过: n=5, 10种解")
    assert s.totalNQueens(8) == 92
    print("✓ 测试4通过: n=8, 92种解")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
逐行放置皇后。每一行尝试每一列，若当前位置与已放置的皇后不冲突（不同列、不同主对角线、不同副对角线），则放置并递归到下一行。
不需要显式棋盘；只用三个集合追踪已占用位置，到第 n 行收集一个解。

图示：

    n = 4 的两种解法：

    解法1:                解法2:
    ┌───┬───┬───┬───┐   ┌───┬───┬───┬───┐
    │   │   │ Q │   │   │ Q │   │   │   │
    ├───┼───┼───┼───┤   ├───┼───┼───┼───┤
    │ Q │   │   │   │   │   │   │   │ Q │
    ├───┼───┼───┼───┤   ├───┼───┼───┼───┤
    │   │   │   │ Q │   │   │   │ Q │   │
    ├───┼───┼───┼───┤   ├───┼───┼───┼───┤
    │   │ Q │   │   │   │   │ Q │   │   │
    └───┴───┴───┴───┘   └───┴───┴───┴───┘

    三种冲突示意（已放置皇后 Q）：

    ┌──────────────────────────────────────┐
    │       列冲突:  (r, c) 同列 → c 相等 │
    │                                      │
    │       主对角线: r - c 相等           │
    │         Q . . .                      │
    │         . Q . .     ← r-c 都是 0    │
    │         . . Q .                      │
    │                                      │
    │       副对角线: r + c 相等           │
    │         . . . Q                      │
    │         . . Q .     ← r+c 都是 3    │
    │         . Q . .                      │
    └──────────────────────────────────────┘

    回溯过程（n=4）:
    ┌──────────────────────────────────────┐
    │  row=0: 尝试 col=0                   │
    │   row=1: 尝试 col=2                  │
    │    row=2: 尝试 col=... (冲突，回溯)   │
    │   ...                                │
    │  到达 row=4 时计数 +1               │
    └──────────────────────────────────────┘

时间复杂度：O(n!) — 上界，因剪枝实际更小
空间复杂度：O(n) — 递归栈 + 三个集合
"""

if __name__ == "__main__":
    test()
