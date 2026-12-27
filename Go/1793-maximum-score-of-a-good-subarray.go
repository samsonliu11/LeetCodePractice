// Time: O(n)
// Space: O(1)
// Topic: Two Pointers, Greedy

func maximumScore(nums []int, k int) int {
	left, right := k, k
	lowest, best := nums[k], nums[k]
	for left > 0 || right < len(nums)-1 {
		// Extending toward the larger neighbor keeps the minimum as high as possible.
		if right == len(nums)-1 || left > 0 && nums[left-1] > nums[right+1] {
			left--
			lowest = min(lowest, nums[left])
		} else {
			right++
			lowest = min(lowest, nums[right])
		}
		best = max(best, lowest*(right-left+1))
	}
	return best
}
