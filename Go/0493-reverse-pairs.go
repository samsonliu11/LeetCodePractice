// Time: O(n log n)
// Space: O(n)
// Topic: Array, Divide and Conquer, Merge Sort

import "slices"

func reversePairs(nums []int) int {
	from, to := slices.Clone(nums), make([]int, len(nums))
	count := 0
	for width := 1; width < len(nums); width *= 2 {
		for low := 0; low < len(nums); low += 2 * width {
			middle, high := min(low+width, len(nums)), min(low+2*width, len(nums))
			left, right := from[low:middle], from[middle:high]
			// Both halves are sorted, so the matching prefix of the right one only grows.
			smaller := 0
			for _, x := range left {
				for smaller < len(right) && x > 2*right[smaller] {
					smaller++
				}
				count += smaller
			}
			i, j := 0, 0
			for k := low; k < high; k++ {
				if j == len(right) || i < len(left) && left[i] <= right[j] {
					to[k] = left[i]
					i++
				} else {
					to[k] = right[j]
					j++
				}
			}
		}
		from, to = to, from
	}
	return count
}
