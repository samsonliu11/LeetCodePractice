// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack

func canSeePersonsCount(heights []int) []int {
	visible := make([]int, len(heights))
	// The stack holds the people that someone further left could still see, tallest at the bottom.
	var stack []int
	for i := len(heights) - 1; i >= 0; i-- {
		for len(stack) > 0 && stack[len(stack)-1] < heights[i] {
			stack = stack[:len(stack)-1]
			visible[i]++
		}
		if len(stack) > 0 {
			visible[i]++
		}
		stack = append(stack, heights[i])
	}
	return visible
}
