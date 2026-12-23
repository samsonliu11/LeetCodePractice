# LeetCodePractice

C++17 and Python 3 solutions to coding problems.

| Problem | Solution |
|---|---|
| Coding Interviews 1: Assignment Operator Functions | [C++](C++/Q1MyString.cpp) |

## Coding Interviews 1: Assignment Operator Functions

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

## LeetCode problem index

80 distinct problems (45 Hard, 35 Medium), each implemented in one language: 40 in C++ and 40 in Python. Results come from local tests, not official LeetCode verdicts.

| ID | Problem | Difficulty | Solution | Time | Space |
|---|---|---|---|---|---|
| 4 | [Median of Two Sorted Arrays](https://leetcode.com/problems/median-of-two-sorted-arrays/) | Hard | [C++](C++/0004-median-of-two-sorted-arrays.cpp) | O(log(min(m, n))) | O(1) |
| 10 | [Regular Expression Matching](https://leetcode.com/problems/regular-expression-matching/) | Hard | [C++](C++/0010-regular-expression-matching.cpp) | O(m \* n) | O(n) |
| 23 | [Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/) | Hard | [C++](C++/0023-merge-k-sorted-lists.cpp) | O(n log k) | O(k) |
| 41 | [First Missing Positive](https://leetcode.com/problems/first-missing-positive/) | Hard | [C++](C++/0041-first-missing-positive.cpp) | O(n) | O(1) |
| 44 | [Wildcard Matching](https://leetcode.com/problems/wildcard-matching/) | Hard | [C++](C++/0044-wildcard-matching.cpp) | O(m \* n) | O(1) |
| 137 | [Single Number II](https://leetcode.com/problems/single-number-ii/) | Medium | [C++](C++/0137-single-number-ii.cpp) | O(n) | O(1) |
| 140 | [Word Break II](https://leetcode.com/problems/word-break-ii/) | Hard | [Python](Python/0140-word-break-ii.py) | O(n \* L^2 + A \* n) for longest word L and A answers | O(A \* n) |
| 146 | [LRU Cache](https://leetcode.com/problems/lru-cache/) | Medium | [C++](C++/0146-lru-cache.cpp) | O(1) expected per get/put | O(capacity) |
| 208 | [Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) | Medium | [C++](C++/0208-implement-trie-prefix-tree.cpp) | O(L) per operation for length L | O(total inserted length) |
| 210 | [Course Schedule II](https://leetcode.com/problems/course-schedule-ii/) | Medium | [Python](Python/0210-course-schedule-ii.py) | O(V + E) | O(V + E) |
| 211 | [Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/) | Medium | [C++](C++/0211-design-add-and-search-words-data-structure.cpp) | O(L) per addWord, O(26^d \* L) per search with d dots | O(total inserted length) |
| 212 | [Word Search II](https://leetcode.com/problems/word-search-ii/) | Hard | [C++](C++/0212-word-search-ii.cpp) | O(W + m \* n \* 3^L) for total word length W and longest word L | O(W) |
| 215 | [Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/) | Medium | [Python](Python/0215-kth-largest-element-in-an-array.py) | O(n log k) | O(k) |
| 218 | [The Skyline Problem](https://leetcode.com/problems/the-skyline-problem/) | Hard | [C++](C++/0218-the-skyline-problem.cpp) | O(n log n) | O(n) |
| 224 | [Basic Calculator](https://leetcode.com/problems/basic-calculator/) | Hard | [Python](Python/0224-basic-calculator.py) | O(n) | O(n) |
| 239 | [Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/) | Hard | [Python](Python/0239-sliding-window-maximum.py) | O(n) | O(k) |
| 287 | [Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/) | Medium | [C++](C++/0287-find-the-duplicate-number.cpp) | O(n) | O(1) |
| 295 | [Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/) | Hard | [Python](Python/0295-find-median-from-data-stream.py) | O(log n) per addNum, O(1) per findMedian | O(n) |
| 307 | [Range Sum Query - Mutable](https://leetcode.com/problems/range-sum-query-mutable/) | Medium | [C++](C++/0307-range-sum-query-mutable.cpp) | O(n) construction, O(log n) per update/sumRange | O(n) |
| 315 | [Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) | Hard | [Python](Python/0315-count-of-smaller-numbers-after-self.py) | O(n log n) | O(n) |
| 322 | [Coin Change](https://leetcode.com/problems/coin-change/) | Medium | [Python](Python/0322-coin-change.py) | O(n \* amount) | O(amount) |
| 327 | [Count of Range Sum](https://leetcode.com/problems/count-of-range-sum/) | Hard | [C++](C++/0327-count-of-range-sum.cpp) | O(n log n) | O(n) |
| 347 | [Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) | Medium | [Python](Python/0347-top-k-frequent-elements.py) | O(n) | O(n) |
| 355 | [Design Twitter](https://leetcode.com/problems/design-twitter/) | Medium | [Python](Python/0355-design-twitter.py) | O(u) per getNewsFeed for u users with tweets, O(1) expected otherwise | O(users + follows) |
| 378 | [Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/) | Medium | [Python](Python/0378-kth-smallest-element-in-a-sorted-matrix.py) | O(n log R) for value range R | O(1) |
| 394 | [Decode String](https://leetcode.com/problems/decode-string/) | Medium | [Python](Python/0394-decode-string.py) | O(n + d \* L) for nesting depth d and output length L | O(n + L) |
| 416 | [Partition Equal Subset Sum](https://leetcode.com/problems/partition-equal-subset-sum/) | Medium | [Python](Python/0416-partition-equal-subset-sum.py) | O(n \* S / w) for total S and word size w | O(S / w) |
| 432 | [All O\`one Data Structure](https://leetcode.com/problems/all-oone-data-structure/) | Hard | [C++](C++/0432-all-oone-data-structure.cpp) | O(1) expected per operation for bounded key length | O(k) for k distinct keys |
| 460 | [LFU Cache](https://leetcode.com/problems/lfu-cache/) | Hard | [C++](C++/0460-lfu-cache.cpp) | O(1) expected per get/put | O(capacity) |
| 480 | [Sliding Window Median](https://leetcode.com/problems/sliding-window-median/) | Hard | [Python](Python/0480-sliding-window-median.py) | O(n log n) | O(n) |
| 493 | [Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) | Hard | [Python](Python/0493-reverse-pairs.py) | O(n log n) | O(n) |
| 502 | [IPO](https://leetcode.com/problems/ipo/) | Hard | [Python](Python/0502-ipo.py) | O(n log n + k log n) | O(n) |
| 621 | [Task Scheduler](https://leetcode.com/problems/task-scheduler/) | Medium | [C++](C++/0621-task-scheduler.cpp) | O(n) | O(1) |
| 630 | [Course Schedule III](https://leetcode.com/problems/course-schedule-iii/) | Hard | [C++](C++/0630-course-schedule-iii.cpp) | O(n log n) | O(n) |
| 715 | [Range Module](https://leetcode.com/problems/range-module/) | Hard | [C++](C++/0715-range-module.cpp) | O(log n) amortized per addRange/removeRange, O(log n) per queryRange | O(n) |
| 719 | [Find K-th Smallest Pair Distance](https://leetcode.com/problems/find-k-th-smallest-pair-distance/) | Hard | [Python](Python/0719-find-k-th-smallest-pair-distance.py) | O(n log n + n log D) for value range D | O(n) |
| 722 | [Remove Comments](https://leetcode.com/problems/remove-comments/) | Medium | [Python](Python/0722-remove-comments.py) | O(n) for n source characters | O(n) |
| 726 | [Number of Atoms](https://leetcode.com/problems/number-of-atoms/) | Hard | [Python](Python/0726-number-of-atoms.py) | O(n + a log a) for a distinct atoms | O(n) |
| 729 | [My Calendar I](https://leetcode.com/problems/my-calendar-i/) | Medium | [Python](Python/0729-my-calendar-i.py) | O(log n) search plus O(n) list insertion per book | O(n) |
| 732 | [My Calendar III](https://leetcode.com/problems/my-calendar-iii/) | Hard | [C++](C++/0732-my-calendar-iii.cpp) | O(log n + s) per book for s boundaries inside the interval | O(n) |
| 743 | [Network Delay Time](https://leetcode.com/problems/network-delay-time/) | Medium | [C++](C++/0743-network-delay-time.cpp) | O((V + E) log E) | O(V + E) |
| 787 | [Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/) | Medium | [Python](Python/0787-cheapest-flights-within-k-stops.py) | O(k \* E) | O(V) |
| 805 | [Split Array With Same Average](https://leetcode.com/problems/split-array-with-same-average/) | Hard | [C++](C++/0805-split-array-with-same-average.cpp) | O(n^2 \* S / w) for S = n \* max(nums) / 2 and word size w | O(n \* S / w) |
| 847 | [Shortest Path Visiting All Nodes](https://leetcode.com/problems/shortest-path-visiting-all-nodes/) | Hard | [Python](Python/0847-shortest-path-visiting-all-nodes.py) | O(2^n \* n^2) | O(2^n \* n) |
| 862 | [Shortest Subarray with Sum at Least K](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/) | Hard | [Python](Python/0862-shortest-subarray-with-sum-at-least-k.py) | O(n) | O(n) |
| 879 | [Profitable Schemes](https://leetcode.com/problems/profitable-schemes/) | Hard | [C++](C++/0879-profitable-schemes.cpp) | O(g \* n \* minProfit) for g groups | O(n \* minProfit) |
| 895 | [Maximum Frequency Stack](https://leetcode.com/problems/maximum-frequency-stack/) | Hard | [C++](C++/0895-maximum-frequency-stack.cpp) | O(1) expected amortized per push/pop | O(n) |
| 973 | [K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/) | Medium | [Python](Python/0973-k-closest-points-to-origin.py) | O(n log k) | O(k) |
| 981 | [Time Based Key-Value Store](https://leetcode.com/problems/time-based-key-value-store/) | Medium | [Python](Python/0981-time-based-key-value-store.py) | O(1) amortized expected per set, O(log n) per get | O(n) |
| 1000 | [Minimum Cost to Merge Stones](https://leetcode.com/problems/minimum-cost-to-merge-stones/) | Hard | [Python](Python/1000-minimum-cost-to-merge-stones.py) | O(n^3 / k) | O(n^2) |
| 1115 | [Print FooBar Alternately](https://leetcode.com/problems/print-foobar-alternately/) | Medium | [C++](C++/1115-print-foobar-alternately.cpp) | O(n) per thread | O(1) |
| 1116 | [Print Zero Even Odd](https://leetcode.com/problems/print-zero-even-odd/) | Medium | [C++](C++/1116-print-zero-even-odd.cpp) | O(n) per thread | O(1) |
| 1117 | [Building H2O](https://leetcode.com/problems/building-h2o/) | Medium | [C++](C++/1117-building-h2o.cpp) | O(1) critical-section work per wake-up | O(1) |
| 1125 | [Smallest Sufficient Team](https://leetcode.com/problems/smallest-sufficient-team/) | Hard | [C++](C++/1125-smallest-sufficient-team.cpp) | O(2^m \* n) for m skills and n people | O(2^m) |
| 1146 | [Snapshot Array](https://leetcode.com/problems/snapshot-array/) | Medium | [Python](Python/1146-snapshot-array.py) | O(1) amortized expected per set, O(1) per snap, O(log n) per get | O(number of set calls) |
| 1192 | [Critical Connections in a Network](https://leetcode.com/problems/critical-connections-in-a-network/) | Hard | [C++](C++/1192-critical-connections-in-a-network.cpp) | O(V + E) | O(V + E) |
| 1195 | [Fizz Buzz Multithreaded](https://leetcode.com/problems/fizz-buzz-multithreaded/) | Medium | [C++](C++/1195-fizz-buzz-multithreaded.cpp) | O(n) per thread | O(1) |
| 1203 | [Sort Items by Groups Respecting Dependencies](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/) | Hard | [Python](Python/1203-sort-items-by-groups-respecting-dependencies.py) | O(n + m + E) | O(n + m + E) |
| 1206 | [Design Skiplist](https://leetcode.com/problems/design-skiplist/) | Hard | [C++](C++/1206-design-skiplist.cpp) | O(log n) expected per operation | O(n) expected |
| 1226 | [The Dining Philosophers](https://leetcode.com/problems/the-dining-philosophers/) | Medium | [C++](C++/1226-the-dining-philosophers.cpp) | O(1) per call, excluding lock waits | O(1) |
| 1235 | [Maximum Profit in Job Scheduling](https://leetcode.com/problems/maximum-profit-in-job-scheduling/) | Hard | [Python](Python/1235-maximum-profit-in-job-scheduling.py) | O(n log n) | O(n) |
| 1353 | [Maximum Number of Events That Can Be Attended](https://leetcode.com/problems/maximum-number-of-events-that-can-be-attended/) | Medium | [Python](Python/1353-maximum-number-of-events-that-can-be-attended.py) | O(n log n) | O(n) |
| 1396 | [Design Underground System](https://leetcode.com/problems/design-underground-system/) | Medium | [Python](Python/1396-design-underground-system.py) | O(1) expected per operation | O(active trips + routes) |
| 1438 | [Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/) | Medium | [Python](Python/1438-longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit.py) | O(n) | O(n) |
| 1489 | [Find Critical and Pseudo-Critical Edges in Minimum Spanning Tree](https://leetcode.com/problems/find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree/) | Hard | [C++](C++/1489-find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree.cpp) | O(E^2 \* alpha(V)) | O(V + E) |
| 1494 | [Parallel Courses II](https://leetcode.com/problems/parallel-courses-ii/) | Hard | [C++](C++/1494-parallel-courses-ii.cpp) | O(3^n) | O(2^n) |
| 1514 | [Path with Maximum Probability](https://leetcode.com/problems/path-with-maximum-probability/) | Medium | [Python](Python/1514-path-with-maximum-probability.py) | O((V + E) log E) | O(V + E) |
| 1547 | [Minimum Cost to Cut a Stick](https://leetcode.com/problems/minimum-cost-to-cut-a-stick/) | Hard | [Python](Python/1547-minimum-cost-to-cut-a-stick.py) | O(c^3) for c cuts | O(c^2) |
| 1579 | [Remove Max Number of Edges to Keep Graph Fully Traversable](https://leetcode.com/problems/remove-max-number-of-edges-to-keep-graph-fully-traversable/) | Hard | [C++](C++/1579-remove-max-number-of-edges-to-keep-graph-fully-traversable.cpp) | O((V + E) \* alpha(V)) | O(V) |
| 1649 | [Create Sorted Array through Instructions](https://leetcode.com/problems/create-sorted-array-through-instructions/) | Hard | [Python](Python/1649-create-sorted-array-through-instructions.py) | O(n log V) for maximum value V | O(V) |
| 1751 | [Maximum Number of Events That Can Be Attended II](https://leetcode.com/problems/maximum-number-of-events-that-can-be-attended-ii/) | Hard | [Python](Python/1751-maximum-number-of-events-that-can-be-attended-ii.py) | O(n log n + n \* k) | O(n) |
| 1755 | [Closest Subsequence Sum](https://leetcode.com/problems/closest-subsequence-sum/) | Hard | [Python](Python/1755-closest-subsequence-sum.py) | O(2^(n/2)) | O(2^(n/2)) |
| 1834 | [Single-Threaded CPU](https://leetcode.com/problems/single-threaded-cpu/) | Medium | [C++](C++/1834-single-threaded-cpu.cpp) | O(n log n) | O(n) |
| 1857 | [Largest Color Value in a Directed Graph](https://leetcode.com/problems/largest-color-value-in-a-directed-graph/) | Hard | [C++](C++/1857-largest-color-value-in-a-directed-graph.cpp) | O(26 \* (V + E)) | O(26 \* V + E) |
| 1882 | [Process Tasks Using Servers](https://leetcode.com/problems/process-tasks-using-servers/) | Medium | [C++](C++/1882-process-tasks-using-servers.cpp) | O((n + m) log n) | O(n) |
| 1986 | [Minimum Number of Work Sessions to Finish the Tasks](https://leetcode.com/problems/minimum-number-of-work-sessions-to-finish-the-tasks/) | Medium | [C++](C++/1986-minimum-number-of-work-sessions-to-finish-the-tasks.cpp) | O(n \* 2^n) | O(2^n) |
| 2054 | [Two Best Non-Overlapping Events](https://leetcode.com/problems/two-best-non-overlapping-events/) | Medium | [Python](Python/2054-two-best-non-overlapping-events.py) | O(n log n) | O(n) |
| 2251 | [Number of Flowers in Full Bloom](https://leetcode.com/problems/number-of-flowers-in-full-bloom/) | Hard | [Python](Python/2251-number-of-flowers-in-full-bloom.py) | O((n + p) log n) for n flowers and p people | O(n) |
| 2296 | [Design a Text Editor](https://leetcode.com/problems/design-a-text-editor/) | Hard | [Python](Python/2296-design-a-text-editor.py) | O(L) per addText, O(k) per other operation | O(n) |
| 2402 | [Meeting Rooms III](https://leetcode.com/problems/meeting-rooms-iii/) | Hard | [C++](C++/2402-meeting-rooms-iii.cpp) | O(m log m + (m + n) log n) | O(n + log m) |

## Layout

- `C++/`, `Python/`: solutions, named `XXXX-problem-slug.cpp` or `.py`, starting with `Time: O(...)`, `Space: O(...)` and `Topic: ...` comments
- `tests/cpp/`, `tests/python/`: tests, named `test_XXXX_problem_slug`, plus shared helpers
- `scripts/validate.py`: compiles and tests solutions, with ASan and UBSan for C++ and ThreadSanitizer for concurrency problems

```bash
python3 scripts/validate.py        # everything
python3 scripts/validate.py 1986   # selected problem IDs
```

The numbered solutions, tests, validation script, and CI workflow were written with AI assistance.
