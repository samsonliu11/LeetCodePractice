// Time: O(n * 3^d), d = 10 digits
// Space: O(n * 2^d)
// Topic: Tree, Dynamic Programming, Bitmask

func goodSubtreeSum(vals []int, par []int) int {
	const mod = 1_000_000_007
	const full = 1<<10 - 1
	n := len(vals)
	children := make([][]int, n)
	for v := 1; v < n; v++ {
		children[par[v]] = append(children[par[v]], v)
	}
	total := 0
	// best returns for every set of digits the largest score that uses only these digits.
	var best func(v int) []int
	best = func(v int) []int {
		scores := make([]int, full+1)
		for i, child := range children[v] {
			other := best(child)
			if i == 0 {
				scores = other
				continue
			}
			for set := full; set > 0; set-- {
				most := scores[set]
				for part := set; part > 0; part = (part - 1) & set {
					most = max(most, scores[set^part]+other[part])
				}
				scores[set] = most
			}
		}
		digits, unique := 0, true
		for rest := vals[v]; rest > 0; rest /= 10 {
			unique = unique && digits>>(rest%10)&1 == 0
			digits |= 1 << (rest % 10)
		}
		if unique {
			for set := full; set > 0; set-- {
				if set&digits == digits {
					scores[set] = max(scores[set], scores[set^digits]+vals[v])
				}
			}
		}
		total = (total + scores[full]) % mod
		return scores
	}
	best(0)
	return total
}
