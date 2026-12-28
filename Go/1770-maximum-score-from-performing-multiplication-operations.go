// Time: O(m^2)
// Space: O(m)
// Topic: Array, Dynamic Programming

func maximumScore(nums []int, multipliers []int) int {
	n, m := len(nums), len(multipliers)
	// best[left] is the score of the remaining operations after taking left numbers from the start.
	best := make([]int, m+1)
	for i := m - 1; i >= 0; i-- {
		for left := range i + 1 {
			best[left] = max(
				multipliers[i]*nums[left]+best[left+1],
				multipliers[i]*nums[n-1-i+left]+best[left],
			)
		}
	}
	return best[0]
}
