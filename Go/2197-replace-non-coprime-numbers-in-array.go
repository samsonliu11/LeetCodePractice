// Time: O(n log v), v = largest final value
// Space: O(n)
// Topic: Array, Stack, Number Theory

func replaceNonCoprimes(nums []int) []int {
	var stack []int
	for _, x := range nums {
		// Merging may make the new value share a factor with the one before it.
		for len(stack) > 0 {
			a, b := stack[len(stack)-1], x
			for b > 0 {
				a, b = b, a%b
			}
			if a == 1 {
				break
			}
			x *= stack[len(stack)-1] / a
			stack = stack[:len(stack)-1]
		}
		stack = append(stack, x)
	}
	return stack
}
