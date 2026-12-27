// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, Combinatorics

func numOfWays(n int) int {
	const mod = 1_000_000_007
	// Rows use two colors (like RYR) or three. A two-color row can be followed by three rows of
	// its kind and two of the other, a three-color row by two of each.
	two, three := 6, 6
	for range n - 1 {
		two, three = (3*two+2*three)%mod, (2*two+2*three)%mod
	}
	return (two + three) % mod
}
