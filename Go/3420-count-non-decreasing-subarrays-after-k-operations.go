// Time: O(n)
// Space: O(n)
// Topic: Monotonic Queue, Sliding Window, Two Pointers

func countNonDecreasingSubarrays(nums []int, k int) int64 {
	type block struct{ height, size int }
	// The window grows to the left and shrinks from the right. Blocks are runs that must be
	// raised to a common height; the leftmost block is on top and the lowest.
	var blocks []block
	bottom, cost, total := 0, 0, 0
	right := len(nums) - 1
	for left := len(nums) - 1; left >= 0; left-- {
		current := block{nums[left], 1}
		for len(blocks) > bottom && blocks[len(blocks)-1].height <= current.height {
			top := blocks[len(blocks)-1]
			blocks = blocks[:len(blocks)-1]
			cost += (current.height - top.height) * top.size
			current.size += top.size
		}
		blocks = append(blocks, current)
		for cost > k {
			cost -= blocks[bottom].height - nums[right]
			if blocks[bottom].size--; blocks[bottom].size == 0 {
				bottom++
			}
			right--
		}
		total += right - left + 1
	}
	return int64(total)
}
