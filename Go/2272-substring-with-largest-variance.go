// Time: O(A * n), where A is the alphabet size
// Space: O(A^2)
// Topic: Dynamic Programming, String

func largestVariance(s string) int {
	const letters = 26
	// For letters a and b, score a as +1 and b as -1. Over the substrings ending here, any holds
	// the best sum, possibly empty, and mixed the best sum among those containing b.
	type state struct{ any, mixed int }
	var states [letters][letters]state
	for a := range states {
		for b := range states[a] {
			states[a][b].mixed = -len(s) - 1
		}
	}
	best := 0
	for i := range len(s) {
		c := int(s[i] - 'a')
		for other := range letters {
			if other == c {
				continue
			}
			gain := &states[c][other]
			gain.any++
			gain.mixed++
			best = max(best, gain.mixed)
			loss := &states[other][c]
			loss.mixed = loss.any - 1
			loss.any = max(loss.mixed, 0)
			best = max(best, loss.mixed)
		}
	}
	return best
}
