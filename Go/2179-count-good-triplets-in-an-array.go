// Time: O(n log n)
// Space: O(n)
// Topic: Binary Indexed Tree, Permutation

func goodTriplets(nums1 []int, nums2 []int) int64 {
	n := len(nums1)
	position := make([]int, n)
	for i, x := range nums2 {
		position[x] = i
	}
	tree := make([]int, n+1)
	total := 0
	for i, x := range nums1 {
		at := position[x]
		before := 0
		for j := at; j > 0; j &= j - 1 {
			before += tree[j]
		}
		// Of the later positions in nums2, i-before are taken by values already seen.
		after := n - 1 - at - (i - before)
		total += before * after
		for j := at + 1; j <= n; j += j & -j {
			tree[j]++
		}
	}
	return int64(total)
}
