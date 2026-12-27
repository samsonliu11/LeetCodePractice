// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack, Array

func validSubarraySize(nums []int, threshold int) int {
	// Each element is tried as the minimum of the widest subarray that allows it.
	var stack []int
	for i := 0; i <= len(nums); i++ {
		for len(stack) > 0 && (i == len(nums) || nums[stack[len(stack)-1]] >= nums[i]) {
			lowest := nums[stack[len(stack)-1]]
			stack = stack[:len(stack)-1]
			size := i
			if len(stack) > 0 {
				size = i - stack[len(stack)-1] - 1
			}
			if lowest*size > threshold {
				return size
			}
		}
		stack = append(stack, i)
	}
	return -1
}
