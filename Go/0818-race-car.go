// Time: O(t log t)
// Space: O(t)
// Topic: Math, Dynamic Programming

import "math/bits"

func racecar(target int) int {
	// steps[t] is the shortest program that covers distance t from a standing start.
	steps := make([]int, target+1)
	for t := 1; t <= target; t++ {
		n := bits.Len(uint(t))
		full := 1<<n - 1
		if full == t {
			steps[t] = n
			continue
		}
		// Pass the target with n accelerations and come back.
		steps[t] = n + 1 + steps[full-t]
		// Or stop just before it, back up with m accelerations and start again.
		before := 1<<(n-1) - 1
		for m := range n - 1 {
			steps[t] = min(steps[t], n+m+1+steps[t-before+1<<m-1])
		}
	}
	return steps[target]
}
