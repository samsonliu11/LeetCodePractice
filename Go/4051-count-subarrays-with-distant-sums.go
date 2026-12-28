// Time: O(n log n)
// Space: O(n)
// Topic: Array, Prefix Sum, Divide and Conquer, Merge Sort

func distantSubarrays(nums []int, goal int, k int) int64 {
	n := len(nums)
	total := n * (n + 1) / 2
	if k == 0 {
		return int64(total)
	}
	from, to := make([]int, n+1), make([]int, n+1)
	for i, x := range nums {
		from[i+1] = from[i] + x
	}
	// Remove the subarrays whose sum lies strictly between goal - k and goal + k.
	for width := 1; width <= n; width *= 2 {
		for low := 0; low <= n; low += 2 * width {
			middle, high := min(low+width, n+1), min(low+2*width, n+1)
			left, right := from[low:middle], from[middle:high]
			first, last := 0, 0
			for _, start := range left {
				for first < len(right) && right[first]-start <= goal-k {
					first++
				}
				for last < len(right) && right[last]-start < goal+k {
					last++
				}
				total -= last - first
			}
			i, j := 0, 0
			for at := low; at < high; at++ {
				if j == len(right) || i < len(left) && left[i] <= right[j] {
					to[at] = left[i]
					i++
				} else {
					to[at] = right[j]
					j++
				}
			}
		}
		from, to = to, from
	}
	return int64(total)
}
