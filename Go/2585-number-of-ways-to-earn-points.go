// Time: O(n * target)
// Space: O(target)
// Topic: Dynamic Programming, Knapsack

func waysToReachTarget(target int, types [][]int) int {
	const mod = 1_000_000_007
	ways := make([]int, target+1)
	ways[0] = 1
	for _, kind := range types {
		count, marks := kind[0], kind[1]
		// Allow any number of questions, then remove the choices that use more than count.
		for sum := marks; sum <= target; sum++ {
			ways[sum] = (ways[sum] + ways[sum-marks]) % mod
		}
		for sum := target; sum >= (count+1)*marks; sum-- {
			ways[sum] = (ways[sum] - ways[sum-(count+1)*marks] + mod) % mod
		}
	}
	return ways[target]
}
