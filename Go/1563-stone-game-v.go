// Time: O(n^2)
// Space: O(n^2)
// Topic: Array, Dynamic Programming, Game Theory, Two Pointers

func stoneGameV(stoneValue []int) int {
	n := len(stoneValue)
	// For the row [l, r], fromLeft is the best of sum + score over all rows [l, i] with i <= r,
	// and fromRight the best over all rows [i, r] with i >= l.
	fromLeft, fromRight := make([]int32, n*n), make([]int32, n*n)
	score := int32(0)
	for r := range n {
		fromLeft[r*n+r], fromRight[r*n+r] = int32(stoneValue[r]), int32(stoneValue[r])
		// The longest left part with at most half of the sum ends before split.
		sum, left, split := stoneValue[r], 0, r
		for l := r - 1; l >= 0; l-- {
			sum += stoneValue[l]
			left += stoneValue[l]
			for 2*left > sum {
				split--
				left -= stoneValue[split]
			}
			score = 0
			if split > l {
				score = fromLeft[l*n+split-1]
			}
			// With equal halves the right part may start at split as well.
			start := split + 1
			if 2*left == sum {
				start = split
			}
			if start <= r {
				score = max(score, fromRight[start*n+r])
			}
			at := l*n + r
			fromLeft[at] = max(fromLeft[at-1], int32(sum)+score)
			fromRight[at] = max(fromRight[at+n], int32(sum)+score)
		}
	}
	return int(score)
}
