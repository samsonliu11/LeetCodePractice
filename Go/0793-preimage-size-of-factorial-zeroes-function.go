// Time: O(log k)
// Space: O(1)
// Topic: Math, Greedy

func preimageSizeFZF(k int) int {
	// (5^i)! ends with unit = (5^i - 1) / 4 zeroes, so k is reached iff its greedy
	// representation in these units never needs a digit 5. Each reached k has five preimages.
	unit := 1
	for unit <= k {
		unit = 5*unit + 1
	}
	for ; unit > 0; unit /= 5 {
		if k/unit == 5 {
			return 0
		}
		k %= unit
	}
	return 5
}
