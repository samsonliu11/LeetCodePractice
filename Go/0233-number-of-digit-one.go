// Time: O(log n)
// Space: O(1)
// Topic: Math, Digit Counting

func countDigitOne(n int) int {
	total := 0
	for unit := 1; unit <= n; unit *= 10 {
		// This position holds a 1 for unit numbers in every full cycle of 10 * unit.
		total += n/(10*unit)*unit + min(unit, max(0, n%(10*unit)-unit+1))
	}
	return total
}
