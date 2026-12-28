// Time: O(n)
// Space: O(n)
// Topic: Array, Monotonic Stack

func minMaxSubarraySum(nums []int, k int) int64 {
	n := len(nums)
	total := 0
	stack := make([]int, 0, n)
	// sign 1 adds up the maxima, sign -1 the minima as maxima of the negated numbers.
	for _, sign := range []int{1, -1} {
		stack = stack[:0]
		for i := 0; i <= n; i++ {
			for len(stack) > 0 && (i == n || sign*nums[stack[len(stack)-1]] <= sign*nums[i]) {
				at := stack[len(stack)-1]
				stack = stack[:len(stack)-1]
				before := -1
				if len(stack) > 0 {
					before = stack[len(stack)-1]
				}
				// The subarray may start at left places and end at right places.
				left, right := min(at-before, k), min(i-at, k)
				windows := left * right
				if over := left + right - 1 - k; over > 0 {
					windows -= over * (over + 1) / 2
				}
				total += nums[at] * windows
			}
			stack = append(stack, i)
		}
	}
	return int64(total)
}
