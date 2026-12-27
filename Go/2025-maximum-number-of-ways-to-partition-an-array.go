// Time: O(n)
// Space: O(n)
// Topic: Prefix Sum, Hash Table, Counting

func waysToPartition(nums []int, k int) int {
	total := 0
	for _, x := range nums {
		total += x
	}
	// Split the pivots by whether the changed element lies right (before) or left (after) of them.
	before, after := map[int]int{}, map[int]int{}
	prefix := 0
	for _, x := range nums[:len(nums)-1] {
		prefix += x
		after[2*prefix]++
	}
	best := after[total]
	prefix = 0
	for i, x := range nums {
		change := k - x
		best = max(best, before[total+change]+after[total-change])
		if prefix += x; i < len(nums)-1 {
			after[2*prefix]--
			before[2*prefix]++
		}
	}
	return best
}
