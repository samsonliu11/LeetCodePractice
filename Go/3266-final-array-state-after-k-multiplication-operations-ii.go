// Time: O(n log n * log V + log k), where V is the largest value
// Space: O(n)
// Topic: Heap, Simulation, Math

import "slices"

func getFinalState(nums []int, k int, multiplier int) []int {
	const mod = 1_000_000_007
	n := len(nums)
	result := slices.Clone(nums)
	if multiplier == 1 {
		return result
	}
	// Ids ordered by value, then by index.
	compare := func(a, b int) int {
		if result[a] != result[b] {
			return result[a] - result[b]
		}
		return a - b
	}
	heap := make([]int, n)
	for i := range heap {
		heap[i] = i
	}
	slices.SortFunc(heap, compare)
	top := slices.Max(nums)
	// Simulate until no value can grow without passing the maximum.
	for ; k > 0 && result[heap[0]]*multiplier <= top; k-- {
		id := heap[0]
		result[id] *= multiplier
		i := 0
		for child := 1; child < n; child = 2*i + 1 {
			if child+1 < n && compare(heap[child+1], heap[child]) < 0 {
				child++
			}
			if compare(heap[child], id) >= 0 {
				break
			}
			heap[i] = heap[child]
			i = child
		}
		heap[i] = id
	}
	// From here each operation makes the minimum the new maximum, so the order just rotates.
	slices.SortFunc(heap, compare)
	factor := 1
	for base, e := multiplier, k/n; e > 0; e >>= 1 {
		if e&1 == 1 {
			factor = factor * base % mod
		}
		base = base * base % mod
	}
	for rank, id := range heap {
		result[id] = result[id] * factor % mod
		if rank < k%n {
			result[id] = result[id] * multiplier % mod
		}
	}
	return result
}
