// Time: O(n)
// Space: O(1)
// Topic: Two Pointers, Counting

func countSubarrays(nums []int, minK int, maxK int) int64 {
	total := 0
	// Latest positions of each bound and of a value outside the allowed range.
	lastMin, lastMax, lastBad := -1, -1, -1
	for i, x := range nums {
		if x == minK {
			lastMin = i
		}
		if x == maxK {
			lastMax = i
		}
		if x < minK || x > maxK {
			lastBad = i
		}
		total += max(0, min(lastMin, lastMax)-lastBad)
	}
	return int64(total)
}
