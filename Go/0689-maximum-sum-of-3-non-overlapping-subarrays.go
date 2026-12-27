// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, Sliding Window, Prefix Sum

import "slices"

func maxSumOfThreeSubarrays(nums []int, k int) []int {
	// Three adjacent windows slide together. Strict improvement keeps the earliest starts.
	var sums, best [3]int
	var starts [3][]int
	for end := 1; end <= len(nums); end++ {
		for part := range 3 {
			last := end - (2-part)*k
			if last < 1 {
				continue
			}
			sums[part] += nums[last-1]
			if last > k {
				sums[part] -= nums[last-1-k]
			}
			if last < (part+1)*k {
				continue
			}
			total := sums[part]
			if part > 0 {
				total += best[part-1]
			}
			if total > best[part] {
				best[part] = total
				var before []int
				if part > 0 {
					before = starts[part-1]
				}
				starts[part] = append(slices.Clone(before), last-k)
			}
		}
	}
	return starts[2]
}
