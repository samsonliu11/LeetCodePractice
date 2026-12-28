// Time: O(n)
// Space: O(n)
// Topic: Array, Monotonic Stack, Counting

func numberOfSubarrays(nums []int) int64 {
	type group struct{ value, count int }
	// Strictly decreasing values that still see the current position, with their occurrences.
	var stack []group
	total := 0
	for _, x := range nums {
		for len(stack) > 0 && stack[len(stack)-1].value < x {
			stack = stack[:len(stack)-1]
		}
		if len(stack) == 0 || stack[len(stack)-1].value != x {
			stack = append(stack, group{x, 0})
		}
		stack[len(stack)-1].count++
		total += stack[len(stack)-1].count
	}
	return int64(total)
}
