// Time: O(A * (n + q)), where A is the alphabet size
// Space: O(A * n)
// Topic: Prefix Sum, String

func canMakePalindromeQueries(s string, queries [][]int) []bool {
	n, half := len(s), len(s)/2
	// The right half is read backwards, so both halves must become equal.
	type counts [26]int32
	left, right := make([]counts, half+1), make([]counts, half+1)
	differ := make([]int, half+1)
	for i := range half {
		left[i+1], right[i+1], differ[i+1] = left[i], right[i], differ[i]
		left[i+1][s[i]-'a']++
		right[i+1][s[n-1-i]-'a']++
		if s[i] != s[n-1-i] {
			differ[i+1]++
		}
	}
	check := func(q []int) bool {
		// Half-open ranges [a, b) and [c, d) are free on the left and right, [e, f) on both.
		a, b, c, d := q[0], q[1]+1, n-1-q[3], n-q[2]
		e := max(a, c)
		f := max(e, min(b, d))
		if differ[b]-differ[a]+differ[d]-differ[c]-(differ[f]-differ[e]) != differ[half] {
			return false
		}
		for letter := range 26 {
			// Each free range first serves the positions whose partner is fixed.
			spareLeft := left[b][letter] - left[a][letter] -
				(right[b][letter] - right[a][letter] - (right[f][letter] - right[e][letter]))
			spareRight := right[d][letter] - right[c][letter] -
				(left[d][letter] - left[c][letter] - (left[f][letter] - left[e][letter]))
			if spareLeft < 0 || spareLeft != spareRight {
				return false
			}
		}
		return true
	}
	answer := make([]bool, len(queries))
	for i, q := range queries {
		answer[i] = check(q)
	}
	return answer
}
