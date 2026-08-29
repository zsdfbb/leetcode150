"""
LeetCode 210. 课程表 II (Course Schedule II)

题目描述：
你这个学期必须选修 numCourses 门课程，记为 0 到 numCourses - 1。
在选修某些课程之前需要一些先修课程。请返回你为了学完所有课程所安排的学习顺序。
如果不可能完成所有课程，返回空数组。

示例：
输入：numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
输出：[0,1,2,3]
"""

from typing import List
from collections import deque


class Solution:
    def findOrder(self, numCourses: int, prerequisites: List[List[int]]) -> List[int]:
        graph = [[] for _ in range(numCourses)]
        in_degree = [0] * numCourses

        for course, prereq in prerequisites:
            graph[prereq].append(course)
            in_degree[course] += 1

        queue = deque([i for i in range(numCourses) if in_degree[i] == 0])
        order = []

        while queue:
            node = queue.popleft()
            order.append(node)
            for neighbor in graph[node]:
                in_degree[neighbor] -= 1
                if in_degree[neighbor] == 0:
                    queue.append(neighbor)

        return order if len(order) == numCourses else []


def test():
    s = Solution()
    result = s.findOrder(4, [[1,0],[2,0],[3,1],[3,2]])
    assert len(result) == 4
    print("✓ 测试1通过")
    assert s.findOrder(1, []) == [0]
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

拓扑排序，BFS版本。返回课程学习顺序。
"""

if __name__ == "__main__":
    test()
