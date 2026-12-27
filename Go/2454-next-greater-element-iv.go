// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack

func secondGreaterElement(nums []int) []int {
	answer := make([]int, len(nums))
	// waiting has seen no greater element yet and passed has seen one. Both hold indices of
	// non-increasing values.
	var waiting, passed []int
	for i, x := range nums {
		answer[i] = -1
		for len(passed) > 0 && nums[passed[len(passed)-1]] < x {
			answer[passed[len(passed)-1]] = x
			passed = passed[:len(passed)-1]
		}
		keep := len(waiting)
		for keep > 0 && nums[waiting[keep-1]] < x {
			keep--
		}
		// The rest of passed is at least x, so appending the block keeps it ordered.
		passed = append(passed, waiting[keep:]...)
		waiting = append(waiting[:keep], i)
	}
	return answer
}
