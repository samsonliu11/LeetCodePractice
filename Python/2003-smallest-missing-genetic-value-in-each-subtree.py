# Time: O(n + v) for largest value v
# Space: O(n + v)
# Topic: Tree, Depth-First Search
class Solution:
    def smallestMissingValueSubtree(self, parents: list[int], nums: list[int]) -> list[int]:
        n = len(nums)
        answer = [1] * n
        if 1 not in nums:
            return answer
        children = [[] for _ in range(n)]
        for node in range(1, n):
            children[parents[node]].append(node)

        # Only the ancestors of the value 1 miss something larger, and their subtrees are nested.
        present = [False] * (n + 2)
        node, missing = nums.index(1), 1
        explored = [False] * n
        while node >= 0:
            stack = [node]
            explored[node] = True
            while stack:
                current = stack.pop()
                if nums[current] <= n:
                    present[nums[current]] = True
                for child in children[current]:
                    if not explored[child]:
                        explored[child] = True
                        stack.append(child)
            while present[missing]:
                missing += 1
            answer[node] = missing
            node = parents[node]
        return answer
