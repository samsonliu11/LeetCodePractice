// Time: O(n^2 + q)
// Space: O(n + q)
// Topic: Dynamic Programming, Bit Manipulation, Offline Queries

func maximumSubarrayXor(nums []int, queries [][]int) []int {
	n := len(nums)
	asked := make([][]int, n)
	for i, q := range queries {
		asked[q[0]] = append(asked[q[0]], i)
	}
	answer := make([]int, len(queries))
	// For the current left end, score[r] is the score of nums[left..r] and best[r] the maximum
	// over its subarrays. Scores satisfy s(l, r) = s(l, r-1) ^ s(l+1, r).
	score, best := make([]int, n), make([]int, n)
	for left := n - 1; left >= 0; left-- {
		score[left], best[left] = nums[left], nums[left]
		for right := left + 1; right < n; right++ {
			score[right] ^= score[right-1]
			best[right] = max(best[right], best[right-1], score[right])
		}
		for _, i := range asked[left] {
			answer[i] = best[queries[i][1]]
		}
	}
	return answer
}
