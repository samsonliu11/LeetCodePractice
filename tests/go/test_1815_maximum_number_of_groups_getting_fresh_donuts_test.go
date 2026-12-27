package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxHappyGroups(3, []int{1, 2, 3, 4, 5, 6}), 4)
	equal(t, maxHappyGroups(4, []int{1, 3, 2, 5, 2, 2, 1, 6}), 4)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		size, groups := r.between(1, 9), r.ints(r.between(1, 7), 1, r.pick(9, 1000000000))
		// Search all orders through subsets of served groups.
		best := make([]int, 1<<len(groups))
		for mask := range best {
			sum := 0
			for i, g := range groups {
				sum += g * (mask >> i & 1)
			}
			for i := range groups {
				if mask>>i&1 == 0 {
					gain := 0
					if sum%size == 0 {
						gain = 1
					}
					best[mask|1<<i] = max(best[mask|1<<i], best[mask]+gain)
				}
			}
		}
		equal(t, maxHappyGroups(size, groups), best[len(best)-1], size, groups)
	}
}

func TestLarge(t *testing.T) {
	groups := make([]int, 30)
	for i := range groups {
		groups[i] = i%4 + 1
	}
	equal(t, within(t, 50, func() int { return maxHappyGroups(9, groups) }) >= 7, true)
	equal(t, maxHappyGroups(9, newRandom().ints(30, 1, 1)), 4)
	equal(t, maxHappyGroups(1, groups), 30)
}
