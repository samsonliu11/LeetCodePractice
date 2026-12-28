// Time: O(n)
// Space: O(1)
// Topic: Array, Two Pointers

func trap(height []int) int {
	left, right := 0, len(height)-1
	highestLeft, highestRight := 0, 0
	water := 0
	for left < right {
		highestLeft = max(highestLeft, height[left])
		highestRight = max(highestRight, height[right])
		// The lower side limits the water there, whatever lies in between.
		if highestLeft < highestRight {
			water += highestLeft - height[left]
			left++
		} else {
			water += highestRight - height[right]
			right--
		}
	}
	return water
}
