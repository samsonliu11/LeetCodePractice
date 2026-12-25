# Time: O((n + q) log n)
# Space: O(n)
# Topic: Fenwick Tree, Bit Manipulation, Counting
class Solution:
    def popcountDepth(self, nums: list[int], queries: list[list[int]]) -> list[int]:
        def depth(x):
            steps = 0
            while x > 1:
                x = x.bit_count()
                steps += 1
            return steps

        n = len(nums)
        depths = [depth(x) for x in nums]
        # One Fenwick tree per depth, built in linear time.
        trees = [[0] * (n + 1) for _ in range(6)]
        for i, d in enumerate(depths, 1):
            trees[d][i] = 1
        for tree in trees:
            for i in range(1, n + 1):
                above = i + (i & -i)
                if above <= n:
                    tree[above] += tree[i]
        answer = []
        for query in queries:
            if query[0] == 1:
                _, left, right, k = query
                tree, right, count = trees[k], right + 1, 0
                while right > left:
                    count += tree[right]
                    right &= right - 1
                while left > right:
                    count -= tree[left]
                    left &= left - 1
                answer.append(count)
                continue
            _, index, value = query
            old, new = depths[index], depth(value)
            if old != new:
                depths[index] = new
                i, tree, other = index + 1, trees[old], trees[new]
                while i <= n:
                    tree[i] -= 1
                    other[i] += 1
                    i += i & -i
        return answer
