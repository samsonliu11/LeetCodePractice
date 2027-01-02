// Time: O(n * C), where C is the inversion count required of the whole permutation
// Space: O(n + C)
// Topic: Dynamic Programming, Prefix Sum

func numberOfPermutations(n int, requirements [][]int) int {
	const mod = 1_000_000_007
	required := make([]int, n)
	for i := range required {
		required[i] = -1
	}
	for _, r := range requirements {
		required[r[0]] = r[1]
	}
	// Prefix inversions never decrease, so no count above the final one matters.
	limit := required[n-1]
	ways, next := make([]int, limit+1), make([]int, limit+1)
	ways[0] = 1
	for i, want := range required {
		// Element i adds between 0 and i inversions, independently of the earlier order.
		window := 0
		for c := range next {
			window += ways[c]
			if c > i {
				window -= ways[c-i-1]
			}
			window = (window + mod) % mod
			next[c] = window
			if want >= 0 && c != want {
				next[c] = 0
			}
		}
		ways, next = next, ways
	}
	return ways[limit]
}
