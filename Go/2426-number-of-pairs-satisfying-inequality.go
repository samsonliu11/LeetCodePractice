// Time: O(n log V), where V is the range of differences
// Space: O(V)
// Topic: Binary Indexed Tree, Array

func numberOfPairs(nums1 []int, nums2 []int, diff int) int64 {
	const offset, size = 20001, 40001
	tree := make([]int, size+1)
	pairs := 0
	// With d = nums1 - nums2 the condition becomes d[i] <= d[j] + diff.
	for j := range nums1 {
		rank := nums1[j] - nums2[j] + offset
		for i := min(rank+diff, size); i > 0; i &= i - 1 {
			pairs += tree[i]
		}
		for i := rank; i <= size; i += i & -i {
			tree[i]++
		}
	}
	return int64(pairs)
}
