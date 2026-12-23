# Time: O(n)
# Space: O(n)
# Topic: Hash Table, Bucket Sort
from collections import Counter


class Solution:
    def topKFrequent(self, nums: list[int], k: int) -> list[int]:
        counts = Counter(nums)
        buckets = [[] for _ in range(max(counts.values()) + 1)]
        for value, frequency in counts.items():
            buckets[frequency].append(value)
        result = []
        for bucket in reversed(buckets):
            result.extend(bucket)
            if len(result) >= k:
                break
        return result[:k]
