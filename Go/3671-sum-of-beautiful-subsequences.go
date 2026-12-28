// Time: O(n sqrt(v) + s log v + v log v), s = total number of divisors, v = max(nums)
// Space: O(s + v)
// Topic: Number Theory, Dynamic Programming, Binary Indexed Tree

import "slices"

func totalBeauty(nums []int) int {
	const mod = 1_000_000_007
	limit := slices.Max(nums)
	// quotients[d] lists x/d in input order for every multiple x of d.
	quotients := make([][]int32, limit+1)
	for _, x := range nums {
		for d := 1; d*d <= x; d++ {
			if x%d == 0 {
				quotients[d] = append(quotients[d], int32(x/d))
				if d*d < x {
					quotients[x/d] = append(quotients[x/d], int32(d))
				}
			}
		}
	}
	totient := make([]int, limit+1)
	for d := range totient {
		totient[d] = d
	}
	for p := 2; p <= limit; p++ {
		if totient[p] == p {
			for m := p; m <= limit; m += p {
				totient[m] -= totient[m] / p
			}
		}
	}

	// g is the sum of totient(d) over d | g, so subsequences of multiples of d weigh totient(d).
	total := 0
	buffer := make([]int, limit+1)
	for d := 1; d <= limit; d++ {
		if len(quotients[d]) == 0 {
			continue
		}
		size := limit / d
		tree := buffer[:size+1]
		clear(tree)
		count := 0
		for _, q := range quotients[d] {
			ending := 1
			for at := int(q) - 1; at > 0; at &= at - 1 {
				ending += tree[at]
			}
			ending %= mod
			count += ending
			for at := int(q); at <= size; at += at & -at {
				if tree[at] += ending; tree[at] >= mod {
					tree[at] -= mod
				}
			}
		}
		total = (total + count%mod*totient[d]) % mod
	}
	return total
}
