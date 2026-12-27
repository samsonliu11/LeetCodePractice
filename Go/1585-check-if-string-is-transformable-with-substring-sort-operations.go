// Time: O(n * d), where d = 10 is the number of digits
// Space: O(n)
// Topic: Greedy, Queue, String

func isTransformable(s string, t string) bool {
	var positions [10][]int
	for i := range len(s) {
		positions[s[i]-'0'] = append(positions[s[i]-'0'], i)
	}
	// Sorting pairs lets a digit move left past larger digits only.
	for i := range len(t) {
		digit := t[i] - '0'
		if len(positions[digit]) == 0 {
			return false
		}
		for _, smaller := range positions[:digit] {
			if len(smaller) > 0 && smaller[0] < positions[digit][0] {
				return false
			}
		}
		positions[digit] = positions[digit][1:]
	}
	return true
}
