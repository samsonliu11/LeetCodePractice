// Time: O(n * V^2), where V = 200 bounds the values
// Space: O(V^2)
// Topic: Dynamic Programming, Number Theory

import "slices"

func subsequencePairCount(nums []int) int {
	const mod = 1_000_000_007
	size := slices.Max(nums) + 1
	gcd := make([][]int, size)
	for a := range gcd {
		gcd[a] = make([]int, size)
		for b := range gcd[a] {
			x, y := a, b
			for y > 0 {
				x, y = y, x%y
			}
			gcd[a][b] = x
		}
	}
	// pairs[a*size+b] counts disjoint choices with these divisors; 0 marks an empty sequence.
	pairs := make([]int, size*size)
	pairs[0] = 1
	for _, x := range nums {
		next := slices.Clone(pairs)
		for state, count := range pairs {
			if count == 0 {
				continue
			}
			a, b := state/size, state%size
			next[gcd[a][x]*size+b] += count
			next[a*size+gcd[b][x]] += count
		}
		for state := range next {
			next[state] %= mod
		}
		pairs = next
	}
	total := 0
	for g := 1; g < size; g++ {
		total += pairs[g*size+g]
	}
	return total % mod
}
