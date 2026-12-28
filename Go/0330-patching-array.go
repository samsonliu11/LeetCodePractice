// Time: O(m + log n), m = nums.length
// Space: O(1)
// Topic: Array, Greedy

func minPatches(nums []int, n int) int {
	patches, used := 0, 0
	// All sums below missing can be formed.
	for missing := 1; missing <= n; {
		if used < len(nums) && nums[used] <= missing {
			missing += nums[used]
			used++
		} else {
			missing *= 2
			patches++
		}
	}
	return patches
}
