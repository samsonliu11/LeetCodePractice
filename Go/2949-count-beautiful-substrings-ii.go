// Time: O(n + sqrt(k))
// Space: O(n)
// Topic: String, Prefix Sum, Number Theory, Counting

func beautifulSubstrings(s string, k int) int64 {
	n := len(s)
	// v*v is divisible by k exactly when v is a multiple of root, so lengths are multiples of period.
	root := 1
	for root*root%k != 0 {
		root++
	}
	period := 2 * root
	balance := make([]int32, n+1)
	balance[0] = int32(n)
	for i := range n {
		switch s[i] {
		case 'a', 'e', 'i', 'o', 'u':
			balance[i+1] = balance[i] + 1
		default:
			balance[i+1] = balance[i] - 1
		}
	}
	total := 0
	seen := make([]int32, 2*n+1)
	// Only prefixes of one residue class can be combined.
	for start := 0; start < period && start <= n; start++ {
		for i := start; i <= n; i += period {
			total += int(seen[balance[i]])
			seen[balance[i]]++
		}
		for i := start; i <= n; i += period {
			seen[balance[i]] = 0
		}
	}
	return int64(total)
}
