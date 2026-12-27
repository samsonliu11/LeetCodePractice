// Time: O(n)
// Space: O(1)
// Topic: Sliding Window, Two Pointers

func maxTotalFruits(fruits [][]int, startPos int, k int) int {
	best, sum, left := 0, 0, 0
	for _, fruit := range fruits {
		right := fruit[0]
		sum += fruit[1]
		// Covering an interval costs its length plus the way to its nearer end.
		for left < len(fruits) && fruits[left][0] <= right {
			first := fruits[left][0]
			if right-first+min(max(startPos-first, first-startPos), max(startPos-right, right-startPos)) <= k {
				break
			}
			sum -= fruits[left][1]
			left++
		}
		best = max(best, sum)
	}
	return best
}
