// Time: O(n)
// Space: O(n)
// Topic: Array, Dynamic Programming, Monotonic Queue, Prefix Sum

func findMaximumLength(nums []int) int {
	type state struct{ prefix, needed, length int }
	// A split after j can be followed by a part ending at i once prefix(i) >= needed(j).
	// Later splits leave smaller parts, so only the latest usable one matters.
	queue := make([]state, 1, len(nums)+1)
	head, prefix, length := 0, 0, 0
	for _, x := range nums {
		prefix += x
		for head+1 < len(queue) && queue[head+1].needed <= prefix {
			head++
		}
		from := queue[head]
		length = from.length + 1
		needed := 2*prefix - from.prefix
		for len(queue) > head && queue[len(queue)-1].needed >= needed {
			queue = queue[:len(queue)-1]
		}
		if len(queue) == head {
			// The current source is still needed as long as the new state is not usable.
			queue = append(queue, from)
		}
		queue = append(queue, state{prefix, needed, length})
	}
	return length
}
