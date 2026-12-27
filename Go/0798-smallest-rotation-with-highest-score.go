// Time: O(n)
// Space: O(n)
// Topic: Difference Array, Prefix Sum

func bestRotation(nums []int) int {
	n := len(nums)
	// change[k] is the score difference between the rotations by k and by k-1.
	change := make([]int, n)
	for i, x := range nums {
		// Element i drops below index x at one rotation and returns to the last index at i+1.
		change[(i-x+1+n)%n]--
		change[(i+1)%n]++
	}
	best, score, bestScore := 0, 0, 0
	for k := 1; k < n; k++ {
		if score += change[k]; score > bestScore {
			best, bestScore = k, score
		}
	}
	return best
}
