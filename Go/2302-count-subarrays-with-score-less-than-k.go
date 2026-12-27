// Time: O(n)
// Space: O(1)
// Topic: Sliding Window, Two Pointers

func countSubarrays(nums []int, k int64) int64 {
	total, sum, left := 0, 0, 0
	for right, x := range nums {
		sum += x
		for sum*(right-left+1) >= int(k) {
			sum -= nums[left]
			left++
		}
		total += right - left + 1
	}
	return int64(total)
}
