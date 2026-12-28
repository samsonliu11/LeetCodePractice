// Time: O(n)
// Space: O(n)
// Topic: String, Greedy, Bit Manipulation

import "math/bits"

func maxPartitionsAfterOperations(s string, k int) int {
	n := len(s)
	// Greedy cuts give the fewest parts from either side; mask holds the letters of the open part.
	type side struct {
		closed int
		mask   uint32
	}
	extend := func(from side, letter byte) side {
		mask := from.mask | 1<<(letter-'a')
		if bits.OnesCount32(mask) > k {
			return side{from.closed + 1, 1 << (letter - 'a')}
		}
		return side{from.closed, mask}
	}
	right := make([]side, n+1)
	for i := n - 1; i >= 0; i-- {
		right[i] = extend(right[i+1], s[i])
	}
	best := 0
	var left side
	for i := range n {
		other := right[i+1]
		union := bits.OnesCount32(left.mask | other.mask)
		// Join the open parts around i with the most disruptive letter in between.
		parts := 2
		if min(union+1, 26) <= k {
			parts = 1
		} else if bits.OnesCount32(left.mask) == k && bits.OnesCount32(other.mask) == k && union < 26 {
			parts = 3
		}
		best = max(best, left.closed+other.closed+parts)
		left = extend(left, s[i])
	}
	return best
}
