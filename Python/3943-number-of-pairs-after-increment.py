# Time: O((n / b) * q * m + u * b) for blocks of size b, u updates and m = len(nums1)
# Space: O(n + q)
# Topic: Square Root Decomposition, Hash Table, Counting
from collections import Counter
from itertools import repeat
from operator import add


class Solution:
    def numberOfPairs(self, nums1: list[int], nums2: list[int], queries: list[list[int]]) -> list[int]:
        size = 500
        answer = [0] * sum(query[0] == 2 for query in queries)
        addends = Counter(nums1).items()
        least, most = min(nums1), max(nums1)
        for start in range(0, len(nums2), size):
            block = nums2[start:start + size]
            last = start + len(block) - 1
            # wanted: pair sums asked since the block last changed, less its common shift.
            wanted, places, shift, index = [], [], 0, 0
            low, high = min(block) + least, max(block) + most
            for query in queries:
                if query[0] == 2:
                    # Sums outside the range of the block have no pairs in it.
                    if low <= query[1] - shift <= high:
                        wanted.append(query[1] - shift)
                        places.append(index)
                    index += 1
                    continue
                _, x, y, value = query
                if x <= start and last <= y:
                    shift += value
                elif x <= last and start <= y:
                    if wanted:
                        self.collect(block, wanted, places, addends, answer)
                        wanted, places = [], []
                    left, right = max(x - start, 0), y - start + 1
                    block[left:right] = map(value.__add__, block[left:right])
                    low, high = min(block) + least, max(block) + most
            if wanted:
                self.collect(block, wanted, places, addends, answer)
        return answer

    def collect(self, block, wanted, places, addends, answer):
        get = Counter(block).get
        for x, copies in addends:
            for place, count in zip(places, map(get, map((-x).__add__, wanted), repeat(0))):
                if count:
                    answer[place] += count * copies
