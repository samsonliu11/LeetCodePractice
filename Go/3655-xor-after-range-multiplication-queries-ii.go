// Time: O(n * sqrt(q) + q + V), where V is the largest multiplier
// Space: O(n + q + V)
// Topic: Square Root Decomposition, Difference Array, Number Theory

import "slices"

func xorAfterQueries(nums []int, queries [][]int) int {
	const mod = 1_000_000_007
	n := len(nums)
	values := slices.Clone(nums)
	// Multiplications commute, so queries can be grouped by step; ids are stored plus one.
	first, next := make([]int32, n+1), make([]int32, len(queries))
	updates := make([]int, n+1)
	largest := 1
	for i, q := range queries {
		next[i] = first[q[2]]
		first[q[2]] = int32(i + 1)
		updates[q[2]] += (q[1]-q[0])/q[2] + 1
		largest = max(largest, q[3])
	}
	inverse := make([]int, largest+1)
	inverse[1] = 1
	for v := 2; v <= largest; v++ {
		inverse[v] = (mod - mod/v) * inverse[mod%v] % mod
	}
	factor := make([]int, n)
	for step := 1; step <= n; step++ {
		if updates[step] <= 2*n {
			for id := first[step]; id > 0; id = next[id-1] {
				q := queries[id-1]
				for i := q[0]; i <= q[1]; i += step {
					values[i] = values[i] * q[3] % mod
				}
			}
			continue
		}
		// Enough updates share this step to pay for a full pass over multiplicative differences.
		for i := range factor {
			factor[i] = 1
		}
		for id := first[step]; id > 0; id = next[id-1] {
			q := queries[id-1]
			factor[q[0]] = factor[q[0]] * q[3] % mod
			if end := q[1] + step - (q[1]-q[0])%step; end < n {
				factor[end] = factor[end] * inverse[q[3]] % mod
			}
		}
		for i := range factor {
			if i >= step {
				factor[i] = factor[i] * factor[i-step] % mod
			}
			values[i] = values[i] * factor[i] % mod
		}
	}
	result := 0
	for _, x := range values {
		result ^= x
	}
	return result
}
