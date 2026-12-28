// Time: O(n)
// Space: O(n)
// Topic: Array, Prefix Sum, Counting

func countMajoritySubarrays(nums []int, target int) int64 {
	n := len(nums)
	// Prefix sums of +1 for target and -1 otherwise move by one step at a time.
	seen := make([]int, 2*n+1)
	at := n
	seen[at] = 1
	total, below := 0, 0
	for _, x := range nums {
		if x == target {
			below += seen[at]
			at++
		} else {
			at--
			below -= seen[at]
		}
		seen[at]++
		total += below
	}
	return int64(total)
}
