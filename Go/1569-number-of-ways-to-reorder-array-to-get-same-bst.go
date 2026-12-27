// Time: O(n)
// Space: O(n)
// Topic: Binary Search Tree, Combinatorics, Monotonic Stack

func numOfWays(nums []int) int {
	const mod = 1_000_000_007
	n := len(nums)
	inserted := make([]int, n+2)
	for i, v := range nums {
		inserted[v] = i + 1
	}
	// Node v owns the maximal value range around it that was inserted later. Orders in which
	// every node precedes its subtree number n! divided by the product of subtree sizes.
	factorial, sizes := 1, 1
	left := make([]int, n+2)
	stack := []int{0}
	for v := 1; v <= n+1; v++ {
		for len(stack) > 1 && inserted[stack[len(stack)-1]] > inserted[v] {
			u := stack[len(stack)-1]
			stack = stack[:len(stack)-1]
			sizes = sizes * (v - left[u] - 1) % mod
		}
		left[v] = stack[len(stack)-1]
		stack = append(stack, v)
		if v <= n {
			factorial = factorial * v % mod
		}
	}
	inverse, base := 1, sizes
	for e := mod - 2; e > 0; e >>= 1 {
		if e&1 == 1 {
			inverse = inverse * base % mod
		}
		base = base * base % mod
	}
	return (factorial*inverse + mod - 1) % mod
}
