# LeetCodePractice

[![CI](https://github.com/samsonliu11/LeetCodePractice/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/samsonliu11/LeetCodePractice/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![Python 3](https://img.shields.io/badge/Python-3-blue.svg)
![Problems](https://img.shields.io/badge/problems-80-orange.svg)

C++17 and Python 3 solutions to LeetCode Medium and Hard problems. Every solution states its
time and space complexity and is checked locally against the official examples and edge cases,
with randomized differential tests against a brute-force reference where applicable.

## Statistics

| | Medium | Hard | Total | Hard share |
|---|---:|---:|---:|---:|
| Unique problems | 35 | 45 | 80 | 56.2% |
| C++ solutions | 16 | 24 | 40 | 60.0% |
| Python solutions | 19 | 21 | 40 | 52.5% |

## Categories

| Category | Problems | IDs |
|---|---:|---|
| Dynamic Programming | 14 | [10](https://leetcode.com/problems/regular-expression-matching/), [140](https://leetcode.com/problems/word-break-ii/), [322](https://leetcode.com/problems/coin-change/), [416](https://leetcode.com/problems/partition-equal-subset-sum/), [805](https://leetcode.com/problems/split-array-with-same-average/), [879](https://leetcode.com/problems/profitable-schemes/), [1000](https://leetcode.com/problems/minimum-cost-to-merge-stones/), [1125](https://leetcode.com/problems/smallest-sufficient-team/), [1235](https://leetcode.com/problems/maximum-profit-in-job-scheduling/), [1494](https://leetcode.com/problems/parallel-courses-ii/), [1547](https://leetcode.com/problems/minimum-cost-to-cut-a-stick/), [1751](https://leetcode.com/problems/maximum-number-of-events-that-can-be-attended-ii/), [1857](https://leetcode.com/problems/largest-color-value-in-a-directed-graph/), [1986](https://leetcode.com/problems/minimum-number-of-work-sessions-to-finish-the-tasks/) |
| Heap | 13 | [23](https://leetcode.com/problems/merge-k-sorted-lists/), [215](https://leetcode.com/problems/kth-largest-element-in-an-array/), [218](https://leetcode.com/problems/the-skyline-problem/), [295](https://leetcode.com/problems/find-median-from-data-stream/), [355](https://leetcode.com/problems/design-twitter/), [480](https://leetcode.com/problems/sliding-window-median/), [502](https://leetcode.com/problems/ipo/), [630](https://leetcode.com/problems/course-schedule-iii/), [973](https://leetcode.com/problems/k-closest-points-to-origin/), [1353](https://leetcode.com/problems/maximum-number-of-events-that-can-be-attended/), [1834](https://leetcode.com/problems/single-threaded-cpu/), [1882](https://leetcode.com/problems/process-tasks-using-servers/), [2402](https://leetcode.com/problems/meeting-rooms-iii/) |
| Binary Search | 9 | [4](https://leetcode.com/problems/median-of-two-sorted-arrays/), [378](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/), [719](https://leetcode.com/problems/find-k-th-smallest-pair-distance/), [729](https://leetcode.com/problems/my-calendar-i/), [981](https://leetcode.com/problems/time-based-key-value-store/), [1146](https://leetcode.com/problems/snapshot-array/), [1235](https://leetcode.com/problems/maximum-profit-in-job-scheduling/), [1751](https://leetcode.com/problems/maximum-number-of-events-that-can-be-attended-ii/), [2251](https://leetcode.com/problems/number-of-flowers-in-full-bloom/) |
| Hash Table | 9 | [146](https://leetcode.com/problems/lru-cache/), [347](https://leetcode.com/problems/top-k-frequent-elements/), [355](https://leetcode.com/problems/design-twitter/), [432](https://leetcode.com/problems/all-oone-data-structure/), [460](https://leetcode.com/problems/lfu-cache/), [895](https://leetcode.com/problems/maximum-frequency-stack/), [981](https://leetcode.com/problems/time-based-key-value-store/), [1146](https://leetcode.com/problems/snapshot-array/), [1396](https://leetcode.com/problems/design-underground-system/) |
| Graph | 7 | [210](https://leetcode.com/problems/course-schedule-ii/), [743](https://leetcode.com/problems/network-delay-time/), [787](https://leetcode.com/problems/cheapest-flights-within-k-stops/), [1192](https://leetcode.com/problems/critical-connections-in-a-network/), [1203](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/), [1514](https://leetcode.com/problems/path-with-maximum-probability/), [1579](https://leetcode.com/problems/remove-max-number-of-edges-to-keep-graph-fully-traversable/) |
| String | 6 | [10](https://leetcode.com/problems/regular-expression-matching/), [44](https://leetcode.com/problems/wildcard-matching/), [208](https://leetcode.com/problems/implement-trie-prefix-tree/), [394](https://leetcode.com/problems/decode-string/), [722](https://leetcode.com/problems/remove-comments/), [2296](https://leetcode.com/problems/design-a-text-editor/) |
| Concurrency | 5 | [1115](https://leetcode.com/problems/print-foobar-alternately/), [1116](https://leetcode.com/problems/print-zero-even-odd/), [1117](https://leetcode.com/problems/building-h2o/), [1195](https://leetcode.com/problems/fizz-buzz-multithreaded/), [1226](https://leetcode.com/problems/the-dining-philosophers/) |
| Greedy | 5 | [44](https://leetcode.com/problems/wildcard-matching/), [502](https://leetcode.com/problems/ipo/), [621](https://leetcode.com/problems/task-scheduler/), [630](https://leetcode.com/problems/course-schedule-iii/), [1353](https://leetcode.com/problems/maximum-number-of-events-that-can-be-attended/) |
| Stack | 5 | [224](https://leetcode.com/problems/basic-calculator/), [394](https://leetcode.com/problems/decode-string/), [726](https://leetcode.com/problems/number-of-atoms/), [895](https://leetcode.com/problems/maximum-frequency-stack/), [2296](https://leetcode.com/problems/design-a-text-editor/) |
| Two Pointers | 5 | [287](https://leetcode.com/problems/find-the-duplicate-number/), [493](https://leetcode.com/problems/reverse-pairs/), [719](https://leetcode.com/problems/find-k-th-smallest-pair-distance/), [1755](https://leetcode.com/problems/closest-subsequence-sum/), [2054](https://leetcode.com/problems/two-best-non-overlapping-events/) |
| Bitmask | 4 | [847](https://leetcode.com/problems/shortest-path-visiting-all-nodes/), [1125](https://leetcode.com/problems/smallest-sufficient-team/), [1494](https://leetcode.com/problems/parallel-courses-ii/), [1986](https://leetcode.com/problems/minimum-number-of-work-sessions-to-finish-the-tasks/) |
| Condition Variable | 3 | [1115](https://leetcode.com/problems/print-foobar-alternately/), [1116](https://leetcode.com/problems/print-zero-even-odd/), [1195](https://leetcode.com/problems/fizz-buzz-multithreaded/) |
| Doubly-Linked List | 3 | [146](https://leetcode.com/problems/lru-cache/), [432](https://leetcode.com/problems/all-oone-data-structure/), [460](https://leetcode.com/problems/lfu-cache/) |
| Fenwick Tree | 3 | [307](https://leetcode.com/problems/range-sum-query-mutable/), [315](https://leetcode.com/problems/count-of-smaller-numbers-after-self/), [1649](https://leetcode.com/problems/create-sorted-array-through-instructions/) |
| Intervals | 3 | [715](https://leetcode.com/problems/range-module/), [729](https://leetcode.com/problems/my-calendar-i/), [732](https://leetcode.com/problems/my-calendar-iii/) |
| Monotonic Deque | 3 | [239](https://leetcode.com/problems/sliding-window-maximum/), [862](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/), [1438](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/) |
| Simulation | 3 | [1834](https://leetcode.com/problems/single-threaded-cpu/), [1882](https://leetcode.com/problems/process-tasks-using-servers/), [2402](https://leetcode.com/problems/meeting-rooms-iii/) |
| Sliding Window | 3 | [239](https://leetcode.com/problems/sliding-window-maximum/), [480](https://leetcode.com/problems/sliding-window-median/), [1438](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/) |
| Topological Sort | 3 | [210](https://leetcode.com/problems/course-schedule-ii/), [1203](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/), [1857](https://leetcode.com/problems/largest-color-value-in-a-directed-graph/) |
| Backtracking | 2 | [140](https://leetcode.com/problems/word-break-ii/), [212](https://leetcode.com/problems/word-search-ii/) |
| Bitset | 2 | [416](https://leetcode.com/problems/partition-equal-subset-sum/), [805](https://leetcode.com/problems/split-array-with-same-average/) |
| Dijkstra | 2 | [743](https://leetcode.com/problems/network-delay-time/), [1514](https://leetcode.com/problems/path-with-maximum-probability/) |
| Interval DP | 2 | [1000](https://leetcode.com/problems/minimum-cost-to-merge-stones/), [1547](https://leetcode.com/problems/minimum-cost-to-cut-a-stick/) |
| Knapsack | 2 | [322](https://leetcode.com/problems/coin-change/), [879](https://leetcode.com/problems/profitable-schemes/) |
| Linked List | 2 | [23](https://leetcode.com/problems/merge-k-sorted-lists/), [1206](https://leetcode.com/problems/design-skiplist/) |
| Merge Sort | 2 | [327](https://leetcode.com/problems/count-of-range-sum/), [493](https://leetcode.com/problems/reverse-pairs/) |
| Ordered Map | 2 | [715](https://leetcode.com/problems/range-module/), [732](https://leetcode.com/problems/my-calendar-iii/) |
| Prefix Sum | 2 | [327](https://leetcode.com/problems/count-of-range-sum/), [862](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/) |
| Sorting | 2 | [2054](https://leetcode.com/problems/two-best-non-overlapping-events/), [2251](https://leetcode.com/problems/number-of-flowers-in-full-bloom/) |
| Trie | 2 | [211](https://leetcode.com/problems/design-add-and-search-words-data-structure/), [212](https://leetcode.com/problems/word-search-ii/) |
| Union-Find | 2 | [1489](https://leetcode.com/problems/find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree/), [1579](https://leetcode.com/problems/remove-max-number-of-edges-to-keep-graph-fully-traversable/) |
| Array | 1 | [41](https://leetcode.com/problems/first-missing-positive/) |
| Barrier | 1 | [1117](https://leetcode.com/problems/building-h2o/) |
| Bellman-Ford | 1 | [787](https://leetcode.com/problems/cheapest-flights-within-k-stops/) |
| Bit Manipulation | 1 | [137](https://leetcode.com/problems/single-number-ii/) |
| Breadth-First Search | 1 | [847](https://leetcode.com/problems/shortest-path-visiting-all-nodes/) |
| Bridge Finding | 1 | [1192](https://leetcode.com/problems/critical-connections-in-a-network/) |
| Bucket Sort | 1 | [347](https://leetcode.com/problems/top-k-frequent-elements/) |
| Coordinate Compression | 1 | [315](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) |
| Counting | 1 | [621](https://leetcode.com/problems/task-scheduler/) |
| Cycle Detection | 1 | [287](https://leetcode.com/problems/find-the-duplicate-number/) |
| Data Stream | 1 | [295](https://leetcode.com/problems/find-median-from-data-stream/) |
| Depth-First Search | 1 | [211](https://leetcode.com/problems/design-add-and-search-words-data-structure/) |
| Design | 1 | [1396](https://leetcode.com/problems/design-underground-system/) |
| Expression Parsing | 1 | [224](https://leetcode.com/problems/basic-calculator/) |
| Geometry | 1 | [973](https://leetcode.com/problems/k-closest-points-to-origin/) |
| In-Place Hashing | 1 | [41](https://leetcode.com/problems/first-missing-positive/) |
| Lock Ordering | 1 | [1226](https://leetcode.com/problems/the-dining-philosophers/) |
| Matrix | 1 | [378](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/) |
| Meet in the Middle | 1 | [1755](https://leetcode.com/problems/closest-subsequence-sum/) |
| Minimum Spanning Tree | 1 | [1489](https://leetcode.com/problems/find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree/) |
| Parsing | 1 | [726](https://leetcode.com/problems/number-of-atoms/) |
| Radix Tree | 1 | [208](https://leetcode.com/problems/implement-trie-prefix-tree/) |
| Randomized Data Structure | 1 | [1206](https://leetcode.com/problems/design-skiplist/) |
| Selection | 1 | [215](https://leetcode.com/problems/kth-largest-element-in-an-array/) |
| State Machine | 1 | [722](https://leetcode.com/problems/remove-comments/) |
| Sweep Line | 1 | [218](https://leetcode.com/problems/the-skyline-problem/) |

## Solutions

| # | Title | C++ | Python | Time | Space | Difficulty |
|---|---|---|---|---|---|---|
| 0004 | [Median of Two Sorted Arrays](https://leetcode.com/problems/median-of-two-sorted-arrays/) | [C++](./C++/0004-median-of-two-sorted-arrays.cpp) |  | _O(log(min(m, n)))_ | _O(1)_ | Hard |
| 0010 | [Regular Expression Matching](https://leetcode.com/problems/regular-expression-matching/) | [C++](./C++/0010-regular-expression-matching.cpp) |  | _O(m * n)_ | _O(n)_ | Hard |
| 0023 | [Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/) | [C++](./C++/0023-merge-k-sorted-lists.cpp) |  | _O(n log k)_ | _O(k)_ | Hard |
| 0041 | [First Missing Positive](https://leetcode.com/problems/first-missing-positive/) | [C++](./C++/0041-first-missing-positive.cpp) |  | _O(n)_ | _O(1)_ | Hard |
| 0044 | [Wildcard Matching](https://leetcode.com/problems/wildcard-matching/) | [C++](./C++/0044-wildcard-matching.cpp) |  | _O(m * n)_ | _O(1)_ | Hard |
| 0137 | [Single Number II](https://leetcode.com/problems/single-number-ii/) | [C++](./C++/0137-single-number-ii.cpp) |  | _O(n)_ | _O(1)_ | Medium |
| 0140 | [Word Break II](https://leetcode.com/problems/word-break-ii/) |  | [Python](./Python/0140-word-break-ii.py) | _O(n * L^2 + A * n) for longest word L and A answers_ | _O(A * n)_ | Hard |
| 0146 | [LRU Cache](https://leetcode.com/problems/lru-cache/) | [C++](./C++/0146-lru-cache.cpp) |  | _O(1) expected per get/put_ | _O(capacity)_ | Medium |
| 0208 | [Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) | [C++](./C++/0208-implement-trie-prefix-tree.cpp) |  | _O(L) per operation for length L_ | _O(total inserted length)_ | Medium |
| 0210 | [Course Schedule II](https://leetcode.com/problems/course-schedule-ii/) |  | [Python](./Python/0210-course-schedule-ii.py) | _O(V + E)_ | _O(V + E)_ | Medium |
| 0211 | [Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/) | [C++](./C++/0211-design-add-and-search-words-data-structure.cpp) |  | _O(L) per addWord, O(26^d * L) per search with d dots_ | _O(total inserted length)_ | Medium |
| 0212 | [Word Search II](https://leetcode.com/problems/word-search-ii/) | [C++](./C++/0212-word-search-ii.cpp) |  | _O(W + m * n * 3^L) for total word length W and longest word L_ | _O(W)_ | Hard |
| 0215 | [Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/) |  | [Python](./Python/0215-kth-largest-element-in-an-array.py) | _O(n log k)_ | _O(k)_ | Medium |
| 0218 | [The Skyline Problem](https://leetcode.com/problems/the-skyline-problem/) | [C++](./C++/0218-the-skyline-problem.cpp) |  | _O(n log n)_ | _O(n)_ | Hard |
| 0224 | [Basic Calculator](https://leetcode.com/problems/basic-calculator/) |  | [Python](./Python/0224-basic-calculator.py) | _O(n)_ | _O(n)_ | Hard |
| 0239 | [Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/) |  | [Python](./Python/0239-sliding-window-maximum.py) | _O(n)_ | _O(k)_ | Hard |
| 0287 | [Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/) | [C++](./C++/0287-find-the-duplicate-number.cpp) |  | _O(n)_ | _O(1)_ | Medium |
| 0295 | [Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/) |  | [Python](./Python/0295-find-median-from-data-stream.py) | _O(log n) per addNum, O(1) per findMedian_ | _O(n)_ | Hard |
| 0307 | [Range Sum Query - Mutable](https://leetcode.com/problems/range-sum-query-mutable/) | [C++](./C++/0307-range-sum-query-mutable.cpp) |  | _O(n) construction, O(log n) per update/sumRange_ | _O(n)_ | Medium |
| 0315 | [Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) |  | [Python](./Python/0315-count-of-smaller-numbers-after-self.py) | _O(n log n)_ | _O(n)_ | Hard |
| 0322 | [Coin Change](https://leetcode.com/problems/coin-change/) |  | [Python](./Python/0322-coin-change.py) | _O(n * amount)_ | _O(amount)_ | Medium |
| 0327 | [Count of Range Sum](https://leetcode.com/problems/count-of-range-sum/) | [C++](./C++/0327-count-of-range-sum.cpp) |  | _O(n log n)_ | _O(n)_ | Hard |
| 0347 | [Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) |  | [Python](./Python/0347-top-k-frequent-elements.py) | _O(n)_ | _O(n)_ | Medium |
| 0355 | [Design Twitter](https://leetcode.com/problems/design-twitter/) |  | [Python](./Python/0355-design-twitter.py) | _O(u) per getNewsFeed for u users with tweets, O(1) expected otherwise_ | _O(users + follows)_ | Medium |
| 0378 | [Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/) |  | [Python](./Python/0378-kth-smallest-element-in-a-sorted-matrix.py) | _O(n log R) for value range R_ | _O(1)_ | Medium |
| 0394 | [Decode String](https://leetcode.com/problems/decode-string/) |  | [Python](./Python/0394-decode-string.py) | _O(n + d * L) for nesting depth d and output length L_ | _O(n + L)_ | Medium |
| 0416 | [Partition Equal Subset Sum](https://leetcode.com/problems/partition-equal-subset-sum/) |  | [Python](./Python/0416-partition-equal-subset-sum.py) | _O(n * S / w) for total S and word size w_ | _O(S / w)_ | Medium |
| 0432 | [All O`one Data Structure](https://leetcode.com/problems/all-oone-data-structure/) | [C++](./C++/0432-all-oone-data-structure.cpp) |  | _O(1) expected per operation for bounded key length_ | _O(k) for k distinct keys_ | Hard |
| 0460 | [LFU Cache](https://leetcode.com/problems/lfu-cache/) | [C++](./C++/0460-lfu-cache.cpp) |  | _O(1) expected per get/put_ | _O(capacity)_ | Hard |
| 0480 | [Sliding Window Median](https://leetcode.com/problems/sliding-window-median/) |  | [Python](./Python/0480-sliding-window-median.py) | _O(n log n)_ | _O(n)_ | Hard |
| 0493 | [Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) |  | [Python](./Python/0493-reverse-pairs.py) | _O(n log n)_ | _O(n)_ | Hard |
| 0502 | [IPO](https://leetcode.com/problems/ipo/) |  | [Python](./Python/0502-ipo.py) | _O(n log n + k log n)_ | _O(n)_ | Hard |
| 0621 | [Task Scheduler](https://leetcode.com/problems/task-scheduler/) | [C++](./C++/0621-task-scheduler.cpp) |  | _O(n)_ | _O(1)_ | Medium |
| 0630 | [Course Schedule III](https://leetcode.com/problems/course-schedule-iii/) | [C++](./C++/0630-course-schedule-iii.cpp) |  | _O(n log n)_ | _O(n)_ | Hard |
| 0715 | [Range Module](https://leetcode.com/problems/range-module/) | [C++](./C++/0715-range-module.cpp) |  | _O(log n) amortized per addRange/removeRange, O(log n) per queryRange_ | _O(n)_ | Hard |
| 0719 | [Find K-th Smallest Pair Distance](https://leetcode.com/problems/find-k-th-smallest-pair-distance/) |  | [Python](./Python/0719-find-k-th-smallest-pair-distance.py) | _O(n log n + n log D) for value range D_ | _O(n)_ | Hard |
| 0722 | [Remove Comments](https://leetcode.com/problems/remove-comments/) |  | [Python](./Python/0722-remove-comments.py) | _O(n) for n source characters_ | _O(n)_ | Medium |
| 0726 | [Number of Atoms](https://leetcode.com/problems/number-of-atoms/) |  | [Python](./Python/0726-number-of-atoms.py) | _O(n + a log a) for a distinct atoms_ | _O(n)_ | Hard |
| 0729 | [My Calendar I](https://leetcode.com/problems/my-calendar-i/) |  | [Python](./Python/0729-my-calendar-i.py) | _O(log n) search plus O(n) list insertion per book_ | _O(n)_ | Medium |
| 0732 | [My Calendar III](https://leetcode.com/problems/my-calendar-iii/) | [C++](./C++/0732-my-calendar-iii.cpp) |  | _O(log n + s) per book for s boundaries inside the interval_ | _O(n)_ | Hard |
| 0743 | [Network Delay Time](https://leetcode.com/problems/network-delay-time/) | [C++](./C++/0743-network-delay-time.cpp) |  | _O((V + E) log E)_ | _O(V + E)_ | Medium |
| 0787 | [Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/) |  | [Python](./Python/0787-cheapest-flights-within-k-stops.py) | _O(k * E)_ | _O(V)_ | Medium |
| 0805 | [Split Array With Same Average](https://leetcode.com/problems/split-array-with-same-average/) | [C++](./C++/0805-split-array-with-same-average.cpp) |  | _O(n^2 * S / w) for S = n * max(nums) / 2 and word size w_ | _O(n * S / w)_ | Hard |
| 0847 | [Shortest Path Visiting All Nodes](https://leetcode.com/problems/shortest-path-visiting-all-nodes/) |  | [Python](./Python/0847-shortest-path-visiting-all-nodes.py) | _O(2^n * n^2)_ | _O(2^n * n)_ | Hard |
| 0862 | [Shortest Subarray with Sum at Least K](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/) |  | [Python](./Python/0862-shortest-subarray-with-sum-at-least-k.py) | _O(n)_ | _O(n)_ | Hard |
| 0879 | [Profitable Schemes](https://leetcode.com/problems/profitable-schemes/) | [C++](./C++/0879-profitable-schemes.cpp) |  | _O(g * n * minProfit) for g groups_ | _O(n * minProfit)_ | Hard |
| 0895 | [Maximum Frequency Stack](https://leetcode.com/problems/maximum-frequency-stack/) | [C++](./C++/0895-maximum-frequency-stack.cpp) |  | _O(1) expected amortized per push/pop_ | _O(n)_ | Hard |
| 0973 | [K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/) |  | [Python](./Python/0973-k-closest-points-to-origin.py) | _O(n log k)_ | _O(k)_ | Medium |
| 0981 | [Time Based Key-Value Store](https://leetcode.com/problems/time-based-key-value-store/) |  | [Python](./Python/0981-time-based-key-value-store.py) | _O(1) amortized expected per set, O(log n) per get_ | _O(n)_ | Medium |
| 1000 | [Minimum Cost to Merge Stones](https://leetcode.com/problems/minimum-cost-to-merge-stones/) |  | [Python](./Python/1000-minimum-cost-to-merge-stones.py) | _O(n^3 / k)_ | _O(n^2)_ | Hard |
| 1115 | [Print FooBar Alternately](https://leetcode.com/problems/print-foobar-alternately/) | [C++](./C++/1115-print-foobar-alternately.cpp) |  | _O(n) per thread_ | _O(1)_ | Medium |
| 1116 | [Print Zero Even Odd](https://leetcode.com/problems/print-zero-even-odd/) | [C++](./C++/1116-print-zero-even-odd.cpp) |  | _O(n) per thread_ | _O(1)_ | Medium |
| 1117 | [Building H2O](https://leetcode.com/problems/building-h2o/) | [C++](./C++/1117-building-h2o.cpp) |  | _O(1) critical-section work per wake-up_ | _O(1)_ | Medium |
| 1125 | [Smallest Sufficient Team](https://leetcode.com/problems/smallest-sufficient-team/) | [C++](./C++/1125-smallest-sufficient-team.cpp) |  | _O(2^m * n) for m skills and n people_ | _O(2^m)_ | Hard |
| 1146 | [Snapshot Array](https://leetcode.com/problems/snapshot-array/) |  | [Python](./Python/1146-snapshot-array.py) | _O(1) amortized expected per set, O(1) per snap, O(log n) per get_ | _O(number of set calls)_ | Medium |
| 1192 | [Critical Connections in a Network](https://leetcode.com/problems/critical-connections-in-a-network/) | [C++](./C++/1192-critical-connections-in-a-network.cpp) |  | _O(V + E)_ | _O(V + E)_ | Hard |
| 1195 | [Fizz Buzz Multithreaded](https://leetcode.com/problems/fizz-buzz-multithreaded/) | [C++](./C++/1195-fizz-buzz-multithreaded.cpp) |  | _O(n) per thread_ | _O(1)_ | Medium |
| 1203 | [Sort Items by Groups Respecting Dependencies](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/) |  | [Python](./Python/1203-sort-items-by-groups-respecting-dependencies.py) | _O(n + m + E)_ | _O(n + m + E)_ | Hard |
| 1206 | [Design Skiplist](https://leetcode.com/problems/design-skiplist/) | [C++](./C++/1206-design-skiplist.cpp) |  | _O(log n) expected per operation_ | _O(n) expected_ | Hard |
| 1226 | [The Dining Philosophers](https://leetcode.com/problems/the-dining-philosophers/) | [C++](./C++/1226-the-dining-philosophers.cpp) |  | _O(1) per call, excluding lock waits_ | _O(1)_ | Medium |
| 1235 | [Maximum Profit in Job Scheduling](https://leetcode.com/problems/maximum-profit-in-job-scheduling/) |  | [Python](./Python/1235-maximum-profit-in-job-scheduling.py) | _O(n log n)_ | _O(n)_ | Hard |
| 1353 | [Maximum Number of Events That Can Be Attended](https://leetcode.com/problems/maximum-number-of-events-that-can-be-attended/) |  | [Python](./Python/1353-maximum-number-of-events-that-can-be-attended.py) | _O(n log n)_ | _O(n)_ | Medium |
| 1396 | [Design Underground System](https://leetcode.com/problems/design-underground-system/) |  | [Python](./Python/1396-design-underground-system.py) | _O(1) expected per operation_ | _O(active trips + routes)_ | Medium |
| 1438 | [Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/) |  | [Python](./Python/1438-longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit.py) | _O(n)_ | _O(n)_ | Medium |
| 1489 | [Find Critical and Pseudo-Critical Edges in Minimum Spanning Tree](https://leetcode.com/problems/find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree/) | [C++](./C++/1489-find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree.cpp) |  | _O(E^2 * alpha(V))_ | _O(V + E)_ | Hard |
| 1494 | [Parallel Courses II](https://leetcode.com/problems/parallel-courses-ii/) | [C++](./C++/1494-parallel-courses-ii.cpp) |  | _O(3^n)_ | _O(2^n)_ | Hard |
| 1514 | [Path with Maximum Probability](https://leetcode.com/problems/path-with-maximum-probability/) |  | [Python](./Python/1514-path-with-maximum-probability.py) | _O((V + E) log E)_ | _O(V + E)_ | Medium |
| 1547 | [Minimum Cost to Cut a Stick](https://leetcode.com/problems/minimum-cost-to-cut-a-stick/) |  | [Python](./Python/1547-minimum-cost-to-cut-a-stick.py) | _O(c^3) for c cuts_ | _O(c^2)_ | Hard |
| 1579 | [Remove Max Number of Edges to Keep Graph Fully Traversable](https://leetcode.com/problems/remove-max-number-of-edges-to-keep-graph-fully-traversable/) | [C++](./C++/1579-remove-max-number-of-edges-to-keep-graph-fully-traversable.cpp) |  | _O((V + E) * alpha(V))_ | _O(V)_ | Hard |
| 1649 | [Create Sorted Array through Instructions](https://leetcode.com/problems/create-sorted-array-through-instructions/) |  | [Python](./Python/1649-create-sorted-array-through-instructions.py) | _O(n log V) for maximum value V_ | _O(V)_ | Hard |
| 1751 | [Maximum Number of Events That Can Be Attended II](https://leetcode.com/problems/maximum-number-of-events-that-can-be-attended-ii/) |  | [Python](./Python/1751-maximum-number-of-events-that-can-be-attended-ii.py) | _O(n log n + n * k)_ | _O(n)_ | Hard |
| 1755 | [Closest Subsequence Sum](https://leetcode.com/problems/closest-subsequence-sum/) |  | [Python](./Python/1755-closest-subsequence-sum.py) | _O(2^(n/2))_ | _O(2^(n/2))_ | Hard |
| 1834 | [Single-Threaded CPU](https://leetcode.com/problems/single-threaded-cpu/) | [C++](./C++/1834-single-threaded-cpu.cpp) |  | _O(n log n)_ | _O(n)_ | Medium |
| 1857 | [Largest Color Value in a Directed Graph](https://leetcode.com/problems/largest-color-value-in-a-directed-graph/) | [C++](./C++/1857-largest-color-value-in-a-directed-graph.cpp) |  | _O(26 * (V + E))_ | _O(26 * V + E)_ | Hard |
| 1882 | [Process Tasks Using Servers](https://leetcode.com/problems/process-tasks-using-servers/) | [C++](./C++/1882-process-tasks-using-servers.cpp) |  | _O((n + m) log n)_ | _O(n)_ | Medium |
| 1986 | [Minimum Number of Work Sessions to Finish the Tasks](https://leetcode.com/problems/minimum-number-of-work-sessions-to-finish-the-tasks/) | [C++](./C++/1986-minimum-number-of-work-sessions-to-finish-the-tasks.cpp) |  | _O(n * 2^n)_ | _O(2^n)_ | Medium |
| 2054 | [Two Best Non-Overlapping Events](https://leetcode.com/problems/two-best-non-overlapping-events/) |  | [Python](./Python/2054-two-best-non-overlapping-events.py) | _O(n log n)_ | _O(n)_ | Medium |
| 2251 | [Number of Flowers in Full Bloom](https://leetcode.com/problems/number-of-flowers-in-full-bloom/) |  | [Python](./Python/2251-number-of-flowers-in-full-bloom.py) | _O((n + p) log n) for n flowers and p people_ | _O(n)_ | Hard |
| 2296 | [Design a Text Editor](https://leetcode.com/problems/design-a-text-editor/) |  | [Python](./Python/2296-design-a-text-editor.py) | _O(L) per addText, O(k) per other operation_ | _O(n)_ | Hard |
| 2402 | [Meeting Rooms III](https://leetcode.com/problems/meeting-rooms-iii/) | [C++](./C++/2402-meeting-rooms-iii.cpp) |  | _O(m log m + (m + n) log n)_ | _O(n + log m)_ | Hard |

## Practice

Exercises that do not correspond to an official LeetCode problem; excluded from the statistics.

| Problem | Solution |
|---|---|
| Coding Interviews 1: Assignment Operator Functions | [C++](./C++/Q1MyString.cpp) |

Add an assignment operator function to the following type.

```cpp
class CMyString
{
public:
  CMyString(char* pData = nullptr);
  CMyString(const CMyString& str);
  ~CMyString(void);

private:
  char* m_pData;
};
```

## Layout

```
C++/        XXXX-problem-slug.cpp   submission-ready C++17 solutions
Python/     XXXX-problem-slug.py    submission-ready Python 3 solutions
tests/      per-solution tests (examples, edge cases, randomized differential checks)
metadata/   official problem titles, slugs, and difficulties
scripts/    validation and README generation
```

## Validation

```bash
python3 scripts/validate.py          # all solutions, including sanitizer builds
python3 scripts/validate.py 4 23     # selected problems
python3 scripts/update_readme.py     # regenerate this file
```

C++ is compiled with `-std=c++17 -O2 -Wall -Wextra`; any warning fails validation.
Tests also run under ASan and UBSan, plus ThreadSanitizer for concurrency problems.
Passing local validation does not imply an official LeetCode verdict.

The numbered solutions, tests, scripts, and CI workflow were written with AI assistance.
