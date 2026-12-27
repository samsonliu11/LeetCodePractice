// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming

func checkRecord(n int) int {
	const mod = 1_000_000_007
	// state[a][l] counts records with a absences that end in exactly l late days.
	state := [2][3]int{{1}}
	for range n {
		var next [2][3]int
		for a := range 2 {
			present := (state[a][0] + state[a][1] + state[a][2]) % mod
			next[a][0] += present
			next[a][1], next[a][2] = state[a][0], state[a][1]
			if a == 0 {
				next[1][0] = present
			}
		}
		next[1][0] %= mod
		state = next
	}
	total := 0
	for _, row := range state {
		total += row[0] + row[1] + row[2]
	}
	return total % mod
}
