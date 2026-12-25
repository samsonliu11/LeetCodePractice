# Time: O(n + t log t * alpha(t)) for threshold t
# Space: O(t)
# Topic: Union-Find, Number Theory
class Solution:
    def countComponents(self, nums: list[int], threshold: int) -> int:
        parent = list(range(threshold + 1))

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        components = len(nums)
        # owner[m]: some given divisor of m; all given divisors of m are mutually connected.
        owner = [0] * (threshold + 1)
        for value in nums:
            root = value
            for multiple in range(value, threshold + 1, value):
                if not owner[multiple]:
                    owner[multiple] = value
                    continue
                other = find(owner[multiple])
                root = find(root)
                if other != root:
                    parent[other] = root
                    components -= 1
        return components
