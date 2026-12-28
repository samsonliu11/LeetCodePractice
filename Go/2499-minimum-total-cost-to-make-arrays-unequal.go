// Time: O(n)
// Space: O(n)
// Topic: Array, Greedy, Counting

func minimumTotalCost(nums1 []int, nums2 []int) int64 {
	n := len(nums1)
	count := make([]int, n+1)
	cost, moving, common := 0, 0, 0
	for i, x := range nums1 {
		if x == nums2[i] {
			cost += i
			moving++
			if count[x]++; count[x] > count[common] {
				common = x
			}
		}
	}
	// Conflicts rotate among themselves through index 0 unless one value fills more than half of
	// them; every extra copy then needs a further index where that value may go.
	extra := 2*count[common] - moving
	for i := 0; i < n && extra > 0; i++ {
		if nums1[i] != nums2[i] && nums1[i] != common && nums2[i] != common {
			cost += i
			extra--
		}
	}
	if extra > 0 {
		return -1
	}
	return int64(cost)
}
