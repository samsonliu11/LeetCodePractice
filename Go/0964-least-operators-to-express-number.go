// Time: O(log(target) / log(x))
// Space: O(1)
// Topic: Math, Dynamic Programming, Greedy

import "math"

func leastOpsExpressTarget(x int, target int) int {
	// exact pays for the digits handled so far, over for the same digits rounded up by one carry.
	// x^i needs i operators including its sign, and 1 is written as x/x with two.
	exact, over := 0, math.MaxInt/2
	level := 0
	for ; target > 0; target /= x {
		digit, price := target%x, level
		if level == 0 {
			price = 2
		}
		exact, over = min(exact+digit*price, over+(digit+1)*price),
			min(exact+(x-digit)*price, over+(x-digit-1)*price)
		level++
	}
	// The first term has no sign in front of it.
	return min(exact, over+max(level, 1)) - 1
}
