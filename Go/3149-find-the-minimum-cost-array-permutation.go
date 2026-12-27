// Time: O(2^n * n^2)
// Space: O(2^n * n)
// Topic: Bitmask, Dynamic Programming, Traveling Salesman

import "math"

func findPermutation(nums []int) []int {
	n := len(nums)
	distance := func(a, b int) int {
		return max(a-nums[b], nums[b]-a)
	}
	// The score is invariant under rotation, so the smallest optimum starts with 0.
	// rest[mask][last] is the least cost to visit everything outside mask and return to 0.
	rest := make([][]int, 1<<n)
	for mask := 1<<n - 1; mask > 0; mask -= 2 {
		rest[mask] = make([]int, n)
		for last := range n {
			if mask == 1<<n-1 {
				rest[mask][last] = distance(last, 0)
				continue
			}
			rest[mask][last] = math.MaxInt
			for next := range n {
				if mask>>next&1 == 0 {
					rest[mask][last] = min(rest[mask][last], distance(last, next)+rest[mask|1<<next][next])
				}
			}
		}
	}
	perm := []int{0}
	for mask, last := 1, 0; len(perm) < n; {
		for next := range n {
			if mask>>next&1 == 0 && rest[mask][last] == distance(last, next)+rest[mask|1<<next][next] {
				perm = append(perm, next)
				mask |= 1 << next
				last = next
				break
			}
		}
	}
	return perm
}
