// Time: O(n log n)
// Space: O(n)
// Topic: Array, Greedy, Sorting

import "slices"

func maxSatisfaction(satisfaction []int) int {
	ordered := slices.Clone(satisfaction)
	slices.Sort(ordered)
	total, sum := 0, 0
	for i := len(ordered) - 1; i >= 0; i-- {
		// Cooking one more dish first delays all chosen ones by a unit.
		sum += ordered[i]
		if sum <= 0 {
			break
		}
		total += sum
	}
	return total
}
