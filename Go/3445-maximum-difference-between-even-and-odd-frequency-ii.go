// Time: O(c^2 * n), c = 5 characters
// Space: O(1)
// Topic: String, Sliding Window, Prefix Sum, Enumeration

import "math"

func maxDifference(s string, k int) int {
	const none = math.MaxInt / 2
	best := -none
	for a := byte('0'); a <= '4'; a++ {
		for b := byte('0'); b <= '4'; b++ {
			if a == b {
				continue
			}
			// lowest[pa][pb] is the least countA-countB over usable starts with these parities.
			lowest := [2][2]int{{none, none}, {none, none}}
			countA, countB, startA, startB := 0, 0, 0, 0
			left := 0
			for right := range len(s) {
				switch s[right] {
				case a:
					countA++
				case b:
					countB++
				}
				// A start is usable with length k and at least one b behind it.
				for right-left+1 >= k && countB > startB {
					entry := &lowest[startA%2][startB%2]
					*entry = min(*entry, startA-startB)
					switch s[left] {
					case a:
						startA++
					case b:
						startB++
					}
					left++
				}
				best = max(best, countA-countB-lowest[1-countA%2][countB%2])
			}
		}
	}
	return best
}
