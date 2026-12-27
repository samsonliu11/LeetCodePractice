// Time: O(n)
// Space: O(1)
// Topic: Combinatorics, Counting, Greedy

import "slices"

func countKSubsequencesWithMaxBeauty(s string, k int) int {
	const mod = 1_000_000_007
	counts := make([]int, 26)
	for _, c := range s {
		counts[c-'a']++
	}
	slices.Sort(counts)
	slices.Reverse(counts)
	if k > 26 || counts[k-1] == 0 {
		return 0
	}
	// Letters tied with the k-th count are interchangeable; all more frequent ones are fixed.
	threshold, total := counts[k-1], 1
	tied, needed := 0, 0
	for i, count := range counts {
		if i < k {
			total = total * count % mod
		}
		if count == threshold {
			tied++
			if i < k {
				needed++
			}
		}
	}
	choices := 1
	for i := 1; i <= needed; i++ {
		choices = choices * (tied - needed + i) / i
	}
	return total * choices % mod
}
