// Time: O(log(n * min(a, b)))
// Space: O(1)
// Topic: Math, Binary Search, Number Theory

import "sort"

func nthMagicalNumber(n int, a int, b int) int {
	gcd := a
	for rest := b; rest > 0; {
		gcd, rest = rest, gcd%rest
	}
	lcm := a / gcd * b
	return sort.Search(n*min(a, b), func(x int) bool { return x/a+x/b-x/lcm >= n }) % 1_000_000_007
}
