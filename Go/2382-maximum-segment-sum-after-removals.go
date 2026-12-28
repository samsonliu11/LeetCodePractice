// Time: O(n)
// Space: O(n)
// Topic: Array, Union-Find, Offline Queries

func maximumSegmentSum(nums []int, removeQueries []int) []int64 {
	n := len(nums)
	// Undo the removals; the two ends of each segment know its other end and its sum.
	far, sum := make([]int, n+2), make([]int64, n+2)
	answer := make([]int64, n)
	var best int64
	for i := n - 1; i >= 0; i-- {
		answer[i] = best
		at := removeQueries[i] + 1
		left, right := at, at
		total := int64(nums[at-1]) + sum[at-1] + sum[at+1]
		if sum[at-1] > 0 {
			left = far[at-1]
		}
		if sum[at+1] > 0 {
			right = far[at+1]
		}
		far[left], far[right] = right, left
		// Interior entries only need to be positive, which marks them as present.
		sum[at], sum[left], sum[right] = total, total, total
		best = max(best, total)
	}
	return answer
}
