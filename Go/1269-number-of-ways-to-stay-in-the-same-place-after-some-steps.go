// Time: O(s * min(s, arrLen)), s = steps
// Space: O(min(s, arrLen))
// Topic: Dynamic Programming

func numWays(steps int, arrLen int) int {
	const mod = 1_000_000_007
	// The pointer has to come back, so it never gets further than half of the steps.
	reach := min(steps/2+1, arrLen)
	ways := make([]int, reach+1)
	ways[0] = 1
	for range steps {
		left := 0
		for i := range reach {
			here := ways[i]
			ways[i] = (left + here + ways[i+1]) % mod
			left = here
		}
	}
	return ways[0]
}
