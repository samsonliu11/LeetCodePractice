// Time: O(n)
// Space: O(n)
// Topic: Sliding Window, Counting

func subarraysWithKDistinct(nums []int, k int) int {
	counts := make([]int, len(nums)+1)
	total, distinct := 0, 0
	// For the current end, starts in [first, last] give exactly k distinct values.
	first, last := 0, 0
	for _, x := range nums {
		if counts[x]++; counts[x] == 1 {
			distinct++
		}
		if distinct > k {
			// The window starts at last and holds a single copy of its first value.
			counts[nums[last]]--
			last++
			first = last
			distinct--
		}
		if distinct == k {
			for counts[nums[last]] > 1 {
				counts[nums[last]]--
				last++
			}
			total += last - first + 1
		}
	}
	return total
}
