# LeetCodePractice

[![CI](https://github.com/samsonliu11/LeetCodePractice/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/samsonliu11/LeetCodePractice/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![Python 3](https://img.shields.io/badge/Python-3-blue.svg)
![Problems](https://img.shields.io/badge/problems-55-orange.svg)

C++17 and Python 3 solutions to LeetCode Medium and Hard problems. Every solution states its
time and space complexity and is checked locally against the official examples, edge cases,
and randomized differential tests against a brute-force reference.

## Statistics

| | Medium | Hard | Total | Hard share |
|---|---:|---:|---:|---:|
| Unique problems | 26 | 29 | 55 | 52.7% |
| C++ solutions | 20 | 23 | 43 | 53.5% |
| Python solutions | 18 | 23 | 41 | 56.1% |

Daily target: C++ 5 Medium + 7 Hard, Python 5 Medium + 7 Hard (24 solutions, at least 58.3% Hard).

## Categories

| Category | Problems | IDs |
|---|---:|---|
| Greedy | 8 | [44](https://leetcode.com/problems/wildcard-matching/), [45](https://leetcode.com/problems/jump-game-ii/), [55](https://leetcode.com/problems/jump-game/), [134](https://leetcode.com/problems/gas-station/), [179](https://leetcode.com/problems/largest-number/), [321](https://leetcode.com/problems/create-maximum-number/), [420](https://leetcode.com/problems/strong-password-checker/), [871](https://leetcode.com/problems/minimum-number-of-refueling-stops/) |
| Computational Geometry | 7 | [149](https://leetcode.com/problems/max-points-on-a-line/), [335](https://leetcode.com/problems/self-crossing/), [391](https://leetcode.com/problems/perfect-rectangle/), [593](https://leetcode.com/problems/valid-square/), [1453](https://leetcode.com/problems/maximum-number-of-darts-inside-of-a-circular-dartboard/), [1610](https://leetcode.com/problems/maximum-number-of-visible-points/), [2280](https://leetcode.com/problems/minimum-lines-to-represent-a-line-chart/) |
| Shortest Path | 7 | [787](https://leetcode.com/problems/cheapest-flights-within-k-stops/), [882](https://leetcode.com/problems/reachable-nodes-in-subdivided-graph/), [1786](https://leetcode.com/problems/number-of-restricted-paths-from-first-to-last-node/), [1976](https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/), [2203](https://leetcode.com/problems/minimum-weighted-subgraph-with-the-required-paths/), [3594](https://leetcode.com/problems/minimum-time-to-transport-all-individuals/), [3928](https://leetcode.com/problems/minimum-cost-to-buy-apples-ii/) |
| Bitmask DP | 6 | [464](https://leetcode.com/problems/can-i-win/), [473](https://leetcode.com/problems/matchsticks-to-square/), [698](https://leetcode.com/problems/partition-to-k-equal-sum-subsets/), [1494](https://leetcode.com/problems/parallel-courses-ii/), [1655](https://leetcode.com/problems/distribute-repeating-integers/), [3594](https://leetcode.com/problems/minimum-time-to-transport-all-individuals/) |
| Advanced String Algorithms | 5 | [5](https://leetcode.com/problems/longest-palindromic-substring/), [214](https://leetcode.com/problems/shortest-palindrome/), [336](https://leetcode.com/problems/palindrome-pairs/), [686](https://leetcode.com/problems/repeated-string-match/), [1044](https://leetcode.com/problems/longest-duplicate-substring/) |
| Binary Search | 5 | [33](https://leetcode.com/problems/search-in-rotated-sorted-array/), [1157](https://leetcode.com/problems/online-majority-element-in-subarray/), [1201](https://leetcode.com/problems/ugly-number-iii/), [2080](https://leetcode.com/problems/range-frequency-queries/), [2250](https://leetcode.com/problems/count-number-of-rectangles-containing-each-point/) |
| Dynamic Programming | 5 | [10](https://leetcode.com/problems/regular-expression-matching/), [787](https://leetcode.com/problems/cheapest-flights-within-k-stops/), [805](https://leetcode.com/problems/split-array-with-same-average/), [1786](https://leetcode.com/problems/number-of-restricted-paths-from-first-to-last-node/), [1976](https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/) |
| Fenwick Tree | 4 | [307](https://leetcode.com/problems/range-sum-query-mutable/), [315](https://leetcode.com/problems/count-of-smaller-numbers-after-self/), [327](https://leetcode.com/problems/count-of-range-sum/), [493](https://leetcode.com/problems/reverse-pairs/) |
| Number Theory | 4 | [204](https://leetcode.com/problems/count-primes/), [866](https://leetcode.com/problems/prime-palindrome/), [952](https://leetcode.com/problems/largest-component-size-by-common-factor/), [1201](https://leetcode.com/problems/ugly-number-iii/) |
| Heap and Priority Queue | 3 | [23](https://leetcode.com/problems/merge-k-sorted-lists/), [871](https://leetcode.com/problems/minimum-number-of-refueling-stops/), [882](https://leetcode.com/problems/reachable-nodes-in-subdivided-graph/) |
| Sorting | 3 | [179](https://leetcode.com/problems/largest-number/), [2250](https://leetcode.com/problems/count-number-of-rectangles-containing-each-point/), [2280](https://leetcode.com/problems/minimum-lines-to-represent-a-line-chart/) |
| Divide and Conquer | 2 | [327](https://leetcode.com/problems/count-of-range-sum/), [493](https://leetcode.com/problems/reverse-pairs/) |
| Game Theory | 2 | [464](https://leetcode.com/problems/can-i-win/), [913](https://leetcode.com/problems/cat-and-mouse/) |
| Monotonic Stack | 2 | [84](https://leetcode.com/problems/largest-rectangle-in-histogram/), [321](https://leetcode.com/problems/create-maximum-number/) |
| Segment Tree | 2 | [307](https://leetcode.com/problems/range-sum-query-mutable/), [1157](https://leetcode.com/problems/online-majority-element-in-subarray/) |
| Union Find | 2 | [685](https://leetcode.com/problems/redundant-connection-ii/), [952](https://leetcode.com/problems/largest-component-size-by-common-factor/) |
| Backtracking | 1 | [39](https://leetcode.com/problems/combination-sum/) |
| Bit Manipulation | 1 | [805](https://leetcode.com/problems/split-array-with-same-average/) |
| Geometry | 1 | [593](https://leetcode.com/problems/valid-square/) |
| Graph Algorithms | 1 | [207](https://leetcode.com/problems/course-schedule/) |
| Hash Table | 1 | [336](https://leetcode.com/problems/palindrome-pairs/) |
| Line Sweep | 1 | [1453](https://leetcode.com/problems/maximum-number-of-darts-inside-of-a-circular-dartboard/) |
| Mathematical Algorithms | 1 | [1093](https://leetcode.com/problems/statistics-from-a-large-sample/) |
| Sliding Window | 1 | [1610](https://leetcode.com/problems/maximum-number-of-visible-points/) |
| Topological Sort | 1 | [913](https://leetcode.com/problems/cat-and-mouse/) |
| Trees and Binary Search Trees | 1 | [98](https://leetcode.com/problems/validate-binary-search-tree/) |
| Trie | 1 | [208](https://leetcode.com/problems/implement-trie-prefix-tree/) |
| Two Pointers | 1 | [44](https://leetcode.com/problems/wildcard-matching/) |

## Solutions

| # | Title | C++ | Python | Time | Space | Difficulty |
|---|---|---|---|---|---|---|
| 0005 | [Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/) | [C++](./C++/0005-longest-palindromic-substring.cpp) | [Python](./Python/0005-longest-palindromic-substring.py) | _O(n)_ | _O(n)_ | Medium |
| 0010 | [Regular Expression Matching](https://leetcode.com/problems/regular-expression-matching/) | [C++](./C++/0010-regular-expression-matching.cpp) | [Python](./Python/0010-regular-expression-matching.py) | _O(m * n)_ | _O(n)_ | Hard |
| 0023 | [Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/) | [C++](./C++/0023-merge-k-sorted-lists.cpp) |  | _O(N * log(k))_ | _O(k)_ | Hard |
| 0033 | [Search in Rotated Sorted Array](https://leetcode.com/problems/search-in-rotated-sorted-array/) | [C++](./C++/0033-search-in-rotated-sorted-array.cpp) |  | _O(log(n))_ | _O(1)_ | Medium |
| 0039 | [Combination Sum](https://leetcode.com/problems/combination-sum/) | [C++](./C++/0039-combination-sum.cpp) |  | _O(n^(t/m + 1)), t = target, m = min(candidates)_ | _O(t/m)_ | Medium |
| 0044 | [Wildcard Matching](https://leetcode.com/problems/wildcard-matching/) | [C++](./C++/0044-wildcard-matching.cpp) | [Python](./Python/0044-wildcard-matching.py) | _O(m * n)_ | C++: _O(1)_<br>Python: _O(n)_ | Hard |
| 0045 | [Jump Game II](https://leetcode.com/problems/jump-game-ii/) |  | [Python](./Python/0045-jump-game-ii.py) | _O(n)_ | _O(1)_ | Medium |
| 0055 | [Jump Game](https://leetcode.com/problems/jump-game/) | [C++](./C++/0055-jump-game.cpp) |  | _O(n)_ | _O(1)_ | Medium |
| 0084 | [Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/) |  | [Python](./Python/0084-largest-rectangle-in-histogram.py) | _O(n)_ | _O(n)_ | Hard |
| 0098 | [Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/) | [C++](./C++/0098-validate-binary-search-tree.cpp) |  | _O(n)_ | _O(h)_ | Medium |
| 0134 | [Gas Station](https://leetcode.com/problems/gas-station/) | [C++](./C++/0134-gas-station.cpp) | [Python](./Python/0134-gas-station.py) | _O(n)_ | _O(1)_ | Medium |
| 0149 | [Max Points on a Line](https://leetcode.com/problems/max-points-on-a-line/) | [C++](./C++/0149-max-points-on-a-line.cpp) | [Python](./Python/0149-max-points-on-a-line.py) | _O(n^2)_ | _O(n)_ | Hard |
| 0179 | [Largest Number](https://leetcode.com/problems/largest-number/) | [C++](./C++/0179-largest-number.cpp) | [Python](./Python/0179-largest-number.py) | C++: _O(n log n * L), L = digits per number_<br>Python: _O(n log n * k)_ | C++: _O(n * L)_<br>Python: _O(n * k)_ | Medium |
| 0204 | [Count Primes](https://leetcode.com/problems/count-primes/) | [C++](./C++/0204-count-primes.cpp) | [Python](./Python/0204-count-primes.py) | _O(n log log n)_ | _O(n)_ | Medium |
| 0207 | [Course Schedule](https://leetcode.com/problems/course-schedule/) |  | [Python](./Python/0207-course-schedule.py) | _O(n + e)_ | _O(n + e)_ | Medium |
| 0208 | [Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) |  | [Python](./Python/0208-implement-trie-prefix-tree.py) | _O(L) per operation, L = word length_ | _O(T), T = total characters inserted_ | Medium |
| 0214 | [Shortest Palindrome](https://leetcode.com/problems/shortest-palindrome/) | [C++](./C++/0214-shortest-palindrome.cpp) | [Python](./Python/0214-shortest-palindrome.py) | _O(n)_ | _O(n)_ | Hard |
| 0307 | [Range Sum Query - Mutable](https://leetcode.com/problems/range-sum-query-mutable/) | [C++](./C++/0307-range-sum-query-mutable.cpp) | [Python](./Python/0307-range-sum-query-mutable.py) | C++: _O(n) build, O(log n) per update and query_<br>Python: _O(n) init, O(log(n)) per update and query_ | _O(n)_ | Medium |
| 0315 | [Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) | [C++](./C++/0315-count-of-smaller-numbers-after-self.cpp) | [Python](./Python/0315-count-of-smaller-numbers-after-self.py) | C++: _O(n log V)_<br>Python: _O(n * log(n))_ | C++: _O(V)_<br>Python: _O(n)_ | Hard |
| 0321 | [Create Maximum Number](https://leetcode.com/problems/create-maximum-number/) | [C++](./C++/0321-create-maximum-number.cpp) | [Python](./Python/0321-create-maximum-number.py) | _O(k * (m + n)^2)_ | _O(m + n)_ | Hard |
| 0327 | [Count of Range Sum](https://leetcode.com/problems/count-of-range-sum/) | [C++](./C++/0327-count-of-range-sum.cpp) | [Python](./Python/0327-count-of-range-sum.py) | _O(n log n)_ | _O(n)_ | Hard |
| 0335 | [Self Crossing](https://leetcode.com/problems/self-crossing/) | [C++](./C++/0335-self-crossing.cpp) | [Python](./Python/0335-self-crossing.py) | _O(n)_ | _O(1)_ | Hard |
| 0336 | [Palindrome Pairs](https://leetcode.com/problems/palindrome-pairs/) | [C++](./C++/0336-palindrome-pairs.cpp) | [Python](./Python/0336-palindrome-pairs.py) | _O(n * k^2)_ | _O(n * k)_ | Hard |
| 0391 | [Perfect Rectangle](https://leetcode.com/problems/perfect-rectangle/) | [C++](./C++/0391-perfect-rectangle.cpp) | [Python](./Python/0391-perfect-rectangle.py) | C++: _O(n log n)_<br>Python: _O(n)_ | _O(n)_ | Hard |
| 0420 | [Strong Password Checker](https://leetcode.com/problems/strong-password-checker/) | [C++](./C++/0420-strong-password-checker.cpp) |  | _O(n)_ | _O(n)_ | Hard |
| 0464 | [Can I Win](https://leetcode.com/problems/can-i-win/) | [C++](./C++/0464-can-i-win.cpp) | [Python](./Python/0464-can-i-win.py) | C++: _O(2^M * M)_<br>Python: _O(m * 2^m)_ | C++: _O(2^M)_<br>Python: _O(2^m)_ | Medium |
| 0473 | [Matchsticks to Square](https://leetcode.com/problems/matchsticks-to-square/) | [C++](./C++/0473-matchsticks-to-square.cpp) | [Python](./Python/0473-matchsticks-to-square.py) | _O(n * 2^n)_ | _O(2^n)_ | Medium |
| 0493 | [Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) | [C++](./C++/0493-reverse-pairs.cpp) | [Python](./Python/0493-reverse-pairs.py) | _O(n log n)_ | _O(n)_ | Hard |
| 0593 | [Valid Square](https://leetcode.com/problems/valid-square/) | [C++](./C++/0593-valid-square.cpp) | [Python](./Python/0593-valid-square.py) | _O(1)_ | _O(1)_ | Medium |
| 0685 | [Redundant Connection II](https://leetcode.com/problems/redundant-connection-ii/) | [C++](./C++/0685-redundant-connection-ii.cpp) |  | _O(n * alpha(n))_ | _O(n)_ | Hard |
| 0686 | [Repeated String Match](https://leetcode.com/problems/repeated-string-match/) | [C++](./C++/0686-repeated-string-match.cpp) | [Python](./Python/0686-repeated-string-match.py) | C++: _O(|a| + |b|)_<br>Python: _O(n + m)_ | C++: _O(|b|)_<br>Python: _O(n + m)_ | Medium |
| 0698 | [Partition to K Equal Sum Subsets](https://leetcode.com/problems/partition-to-k-equal-sum-subsets/) | [C++](./C++/0698-partition-to-k-equal-sum-subsets.cpp) |  | _O(n * 2^n)_ | _O(2^n)_ | Medium |
| 0787 | [Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/) | [C++](./C++/0787-cheapest-flights-within-k-stops.cpp) | [Python](./Python/0787-cheapest-flights-within-k-stops.py) | C++: _O(k * (n + m))_<br>Python: _O(k * E)_ | _O(n)_ | Medium |
| 0805 | [Split Array With Same Average](https://leetcode.com/problems/split-array-with-same-average/) | [C++](./C++/0805-split-array-with-same-average.cpp) | [Python](./Python/0805-split-array-with-same-average.py) | _O(n^2 * S / w)_ | _O(n * S / w)_ | Hard |
| 0866 | [Prime Palindrome](https://leetcode.com/problems/prime-palindrome/) | [C++](./C++/0866-prime-palindrome.cpp) | [Python](./Python/0866-prime-palindrome.py) | C++: _O(sqrt(N) * N^(1/4)) where N is the answer_<br>Python: _O(n)_ | C++: _O(1)_<br>Python: _O(log n)_ | Medium |
| 0871 | [Minimum Number of Refueling Stops](https://leetcode.com/problems/minimum-number-of-refueling-stops/) |  | [Python](./Python/0871-minimum-number-of-refueling-stops.py) | _O(n log n)_ | _O(n)_ | Hard |
| 0882 | [Reachable Nodes In Subdivided Graph](https://leetcode.com/problems/reachable-nodes-in-subdivided-graph/) |  | [Python](./Python/0882-reachable-nodes-in-subdivided-graph.py) | _O((n + m) log n)_ | _O(n + m)_ | Hard |
| 0913 | [Cat and Mouse](https://leetcode.com/problems/cat-and-mouse/) | [C++](./C++/0913-cat-and-mouse.cpp) |  | _O(n^3)_ | _O(n^2)_ | Hard |
| 0952 | [Largest Component Size by Common Factor](https://leetcode.com/problems/largest-component-size-by-common-factor/) | [C++](./C++/0952-largest-component-size-by-common-factor.cpp) | [Python](./Python/0952-largest-component-size-by-common-factor.py) | C++: _O(M log log M + n log M * alpha(n)), M = max(nums)_<br>Python: _O(M log log M + n log M)_ | _O(M)_ | Hard |
| 1044 | [Longest Duplicate Substring](https://leetcode.com/problems/longest-duplicate-substring/) | [C++](./C++/1044-longest-duplicate-substring.cpp) | [Python](./Python/1044-longest-duplicate-substring.py) | C++: _O(n log^2 n)_<br>Python: _O(n log n)_ | _O(n)_ | Hard |
| 1093 | [Statistics from a Large Sample](https://leetcode.com/problems/statistics-from-a-large-sample/) | [C++](./C++/1093-statistics-from-a-large-sample.cpp) |  | _O(V), V = 256_ | _O(1)_ | Medium |
| 1157 | [Online Majority Element In Subarray](https://leetcode.com/problems/online-majority-element-in-subarray/) |  | [Python](./Python/1157-online-majority-element-in-subarray.py) | _O(n + q log n)_ | _O(n)_ | Hard |
| 1201 | [Ugly Number III](https://leetcode.com/problems/ugly-number-iii/) |  | [Python](./Python/1201-ugly-number-iii.py) | _O(log(2 * 10^9))_ | _O(1)_ | Medium |
| 1453 | [Maximum Number of Darts Inside of a Circular Dartboard](https://leetcode.com/problems/maximum-number-of-darts-inside-of-a-circular-dartboard/) | [C++](./C++/1453-maximum-number-of-darts-inside-of-a-circular-dartboard.cpp) |  | _O(n^2 log n)_ | _O(n)_ | Hard |
| 1494 | [Parallel Courses II](https://leetcode.com/problems/parallel-courses-ii/) | [C++](./C++/1494-parallel-courses-ii.cpp) | [Python](./Python/1494-parallel-courses-ii.py) | C++: _O(3^n)_<br>Python: _O(2^n * C(n, k))_ | _O(2^n)_ | Hard |
| 1610 | [Maximum Number of Visible Points](https://leetcode.com/problems/maximum-number-of-visible-points/) |  | [Python](./Python/1610-maximum-number-of-visible-points.py) | _O(n log n)_ | _O(n)_ | Hard |
| 1655 | [Distribute Repeating Integers](https://leetcode.com/problems/distribute-repeating-integers/) |  | [Python](./Python/1655-distribute-repeating-integers.py) | _O(n + m * 3^m)_ | _O(2^m)_ | Hard |
| 1786 | [Number of Restricted Paths From First to Last Node](https://leetcode.com/problems/number-of-restricted-paths-from-first-to-last-node/) | [C++](./C++/1786-number-of-restricted-paths-from-first-to-last-node.cpp) | [Python](./Python/1786-number-of-restricted-paths-from-first-to-last-node.py) | C++: _O((n + m) log n)_<br>Python: _O(m log n)_ | _O(n + m)_ | Medium |
| 1976 | [Number of Ways to Arrive at Destination](https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/) |  | [Python](./Python/1976-number-of-ways-to-arrive-at-destination.py) | _O(m log n)_ | _O(n + m)_ | Medium |
| 2080 | [Range Frequency Queries](https://leetcode.com/problems/range-frequency-queries/) | [C++](./C++/2080-range-frequency-queries.cpp) |  | _O(n) to build, O(log n) per query_ | _O(n)_ | Medium |
| 2203 | [Minimum Weighted Subgraph With the Required Paths](https://leetcode.com/problems/minimum-weighted-subgraph-with-the-required-paths/) | [C++](./C++/2203-minimum-weighted-subgraph-with-the-required-paths.cpp) | [Python](./Python/2203-minimum-weighted-subgraph-with-the-required-paths.py) | _O((n + m) log n)_ | _O(n + m)_ | Hard |
| 2250 | [Count Number of Rectangles Containing Each Point](https://leetcode.com/problems/count-number-of-rectangles-containing-each-point/) | [C++](./C++/2250-count-number-of-rectangles-containing-each-point.cpp) |  | _O((n + q * H) log n), H = 100_ | _O(n)_ | Medium |
| 2280 | [Minimum Lines to Represent a Line Chart](https://leetcode.com/problems/minimum-lines-to-represent-a-line-chart/) |  | [Python](./Python/2280-minimum-lines-to-represent-a-line-chart.py) | _O(n log n)_ | _O(n)_ | Medium |
| 3594 | [Minimum Time to Transport All Individuals](https://leetcode.com/problems/minimum-time-to-transport-all-individuals/) | [C++](./C++/3594-minimum-time-to-transport-all-individuals.cpp) | [Python](./Python/3594-minimum-time-to-transport-all-individuals.py) | C++: _O(m * (3^n + 2^n * n) * log(m * 2^n))_<br>Python: _O(m * 3^n * log(m * 2^n))_ | C++: _O(m * 2^n)_<br>Python: _O(m * 2^n + 3^n)_ | Hard |
| 3928 | [Minimum Cost to Buy Apples II](https://leetcode.com/problems/minimum-cost-to-buy-apples-ii/) | [C++](./C++/3928-minimum-cost-to-buy-apples-ii.cpp) |  | _O(n * (n + m) * log n)_ | _O(n + m)_ | Hard |

## Layout

```
C++/        XXXX-problem-slug.cpp   submission-ready C++17 solutions
Python/     XXXX-problem-slug.py    submission-ready Python 3 solutions
tests/      per-solution tests (examples, edge cases, randomized differential checks)
practice/   exercises that are not LeetCode problems
metadata/   official problem metadata and progress checkpoints
scripts/    validation, README generation, daily workflow
```

## Validation

```bash
python3 scripts/validate.py              # all solutions, including ASan/UBSan builds
python3 scripts/validate.py --ids 5,23   # selected problems
python3 scripts/update_readme.py         # regenerate this file
```

C++ is compiled with `-std=c++17 -O2 -Wall -Wextra`; any warning fails validation.
Passing local validation does not imply an official LeetCode verdict.
