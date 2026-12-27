// Time: O(n + q log n)
// Space: O(n)
// Topic: Segment Tree, Lazy Propagation

func handleQuery(nums1 []int, nums2 []int, queries [][]int) []int64 {
	n, sum := len(nums1), 0
	for _, x := range nums2 {
		sum += x
	}
	// Only the root count is ever read, so flips can stay at their nodes without being pushed.
	ones, flipped := make([]int, 4*n), make([]bool, 4*n)
	var build func(node, left, right int)
	build = func(node, left, right int) {
		if right-left == 1 {
			ones[node] = nums1[left]
			return
		}
		middle := (left + right) / 2
		build(2*node, left, middle)
		build(2*node+1, middle, right)
		ones[node] = ones[2*node] + ones[2*node+1]
	}
	var flip func(node, left, right, from, to int)
	flip = func(node, left, right, from, to int) {
		if to <= left || right <= from {
			return
		}
		if from <= left && right <= to {
			ones[node] = right - left - ones[node]
			flipped[node] = !flipped[node]
			return
		}
		middle := (left + right) / 2
		flip(2*node, left, middle, from, to)
		flip(2*node+1, middle, right, from, to)
		ones[node] = ones[2*node] + ones[2*node+1]
		if flipped[node] {
			ones[node] = right - left - ones[node]
		}
	}
	build(1, 0, n)
	var answers []int64
	for _, query := range queries {
		switch query[0] {
		case 1:
			flip(1, 0, n, query[1], query[2]+1)
		case 2:
			sum += query[1] * ones[1]
		default:
			answers = append(answers, int64(sum))
		}
	}
	return answers
}
