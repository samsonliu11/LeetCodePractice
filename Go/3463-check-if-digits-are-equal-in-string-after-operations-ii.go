// Time: O(n log n)
// Space: O(1)
// Topic: Combinatorics, Lucas Theorem, Number Theory

func hasSameDigits(s string) bool {
	// Digit i ends up with the weight C(m, i) in the first result and C(m, i-1) in the second.
	// Compare modulo 2 and modulo 5 with Lucas' theorem.
	m := len(s) - 2
	small := [5][5]int{{1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 1, 4, 1}}
	even, five := 0, 0
	for i := range m + 1 {
		difference := int(s[i]) - int(s[i+1])
		if i&^m == 0 {
			even += difference
		}
		weight := 1
		for a, b := m, i; b > 0 && weight > 0; a, b = a/5, b/5 {
			weight = weight * small[a%5][b%5] % 5
		}
		five += difference * weight
	}
	return even%2 == 0 && five%5 == 0
}
