// Time: O(n)
// Space: O(1)
// Topic: Array, Two Pointers

func incremovableSubarrayCount(nums []int) int64 {
	n := len(nums)
	kept := 1
	for kept < n && nums[kept-1] < nums[kept] {
		kept++
	}
	if kept == n {
		return int64(n) * int64(n+1) / 2
	}
	// Remove a suffix: any increasing prefix, even an empty one, may stay.
	total := kept + 1
	for right := n - 1; right == n-1 || nums[right] < nums[right+1]; right-- {
		// Keep nums[right:] behind every prefix that ends below nums[right].
		for kept > 0 && nums[kept-1] >= nums[right] {
			kept--
		}
		total += kept + 1
	}
	return int64(total)
}
