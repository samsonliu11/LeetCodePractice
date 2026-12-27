// Time: O(nk)
// Space: O(k)
// Topic: Dynamic Programming, Knapsack, Combinatorics

func sumOfPower(nums []int, k int) int {
	const mod = 1_000_000_007
	// Count pairs of a subsequence and a part of it summing to k: every number is either
	// outside, inside but not in the part, or in both.
	ways := make([]int, k+1)
	ways[0] = 1
	for _, x := range nums {
		for sum := k; sum >= 0; sum-- {
			ways[sum] *= 2
			if sum >= x {
				ways[sum] += ways[sum-x]
			}
			ways[sum] %= mod
		}
	}
	return ways[k]
}
