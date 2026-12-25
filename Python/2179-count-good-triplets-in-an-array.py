# Time: O(n log n)
# Space: O(n)
# Topic: Fenwick Tree, Array, Counting
class Solution:
    def goodTriplets(self, nums1: list[int], nums2: list[int]) -> int:
        n = len(nums1)
        place = [0] * n
        for i, value in enumerate(nums2):
            place[value] = i
        # Fenwick tree over the positions in nums2 of the values already passed in nums1.
        tree = [0] * (n + 1)
        triplets = 0
        for passed, value in enumerate(nums1):
            at = i = place[value]
            before = 0
            while i:
                before += tree[i]
                i &= i - 1
            # Of the n - 1 - at values later in nums2, passed - before came earlier in nums1.
            triplets += before * (n - 1 - at - (passed - before))
            i = at + 1
            while i <= n:
                tree[i] += 1
                i += i & -i
        return triplets
