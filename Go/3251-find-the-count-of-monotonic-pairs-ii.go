// Time: O(n + v log p), v = max(nums), p = 10^9 + 7
// Space: O(1)
// Topic: Array, Math, Combinatorics

func countOfPairs(nums []int) int {
	const mod = 1_000_000_007
	n := len(nums)
	// arr1 has to rise with every rise of nums. The remaining room is shared by n free steps
	// and the space left at the end.
	room := nums[n-1]
	for i := 1; i < n; i++ {
		room -= max(0, nums[i]-nums[i-1])
	}
	if room < 0 {
		return 0
	}
	// C(n+room, room)
	top, bottom := 1, 1
	for i := 1; i <= room; i++ {
		top = top * (n + i) % mod
		bottom = bottom * i % mod
	}
	for exponent := mod - 2; exponent > 0; exponent >>= 1 {
		if exponent&1 == 1 {
			top = top * bottom % mod
		}
		bottom = bottom * bottom % mod
	}
	return top
}
