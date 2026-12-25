# Time: O(n log n + q)
# Space: O(n log n)
# Topic: Sparse Table, Arrays, Range Query
class Solution:
    def maxActiveSectionsAfterTrade(self, s: str, queries: list[list[int]]) -> list[int]:
        n, ones = len(s), s.count("1")
        # Blocks of zeros as [start, stop), and for each position the blocks begun up to it.
        starts, stops, begun, ended = [], [], [], []
        for i, c in enumerate(s):
            if c == "0" and (i == 0 or s[i - 1] == "1"):
                starts.append(i)
            begun.append(len(starts))
            ended.append(len(stops))
            if c == "0" and (i + 1 == n or s[i + 1] == "1"):
                stops.append(i + 1)
        sizes = [b - a for a, b in zip(starts, stops)]
        # table[j][i]: largest sum of two neighboring full blocks among 2^j pairs from pair i on.
        table = [[a + b for a, b in zip(sizes, sizes[1:])]]
        while 2 << len(table) <= 2 * len(table[0]):
            width = 1 << (len(table) - 1)
            table.append(list(map(max, table[-1], table[-1][width:])))
        answer = []
        for l, r in queries:
            first, last = ended[l], begun[r] - 1
            gain = 0
            if first < last:
                # The outer blocks may be cut by the borders of the query.
                left = stops[first] - max(starts[first], l)
                right = min(stops[last], r + 1) - starts[last]
                if last == first + 1:
                    gain = left + right
                else:
                    gain = max(left + sizes[first + 1], sizes[last - 1] + right)
                    pairs = last - first - 2
                    if pairs:
                        level = pairs.bit_length() - 1
                        row = table[level]
                        gain = max(gain, row[first + 1], row[last - 1 - (1 << level)])
            answer.append(ones + gain)
        return answer
