// Time: O(n + q * (log n + log V)), where V bounds the values
// Space: O(n)
// Topic: Segment Tree, Number Theory

func countGoodSubseq(nums []int, p int, queries [][]int) int {
	gcd := func(a, b int) int {
		for b != 0 {
			a, b = b, a%b
		}
		return a
	}
	n := len(nums)
	// Leaves hold x/p for multiples of p and 0, the identity of gcd, otherwise.
	tree := make([]int, 2*n)
	multiples := 0
	set := func(i, x int) {
		if tree[n+i] > 0 {
			multiples--
		}
		tree[n+i] = 0
		if x%p == 0 {
			tree[n+i] = x / p
			multiples++
		}
	}
	for i, x := range nums {
		set(i, x)
	}
	for i := n - 1; i > 0; i-- {
		tree[i] = gcd(tree[2*i], tree[2*i+1])
	}
	good := func() bool {
		if tree[1] != 1 {
			return false
		}
		// A value up to 5*10^4 has at most 6 distinct prime factors, so 7 elements suffice
		// to reach the gcd and a longer array always has one to spare.
		if multiples < n || n > 7 {
			return true
		}
		for skip := range n {
			g := 0
			for i, x := range tree[n:] {
				if i != skip {
					g = gcd(g, x)
				}
			}
			if g == 1 {
				return true
			}
		}
		return false
	}
	count := 0
	for _, q := range queries {
		set(q[0], q[1])
		for i := (n + q[0]) / 2; i > 0; i /= 2 {
			tree[i] = gcd(tree[2*i], tree[2*i+1])
		}
		if good() {
			count++
		}
	}
	return count
}
