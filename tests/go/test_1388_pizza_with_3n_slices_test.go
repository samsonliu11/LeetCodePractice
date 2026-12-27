package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxSizeSlices([]int{1, 2, 3, 4, 5, 6}), 10)
	equal(t, maxSizeSlices([]int{8, 9, 8, 6, 1, 1}), 16)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 400; round++ {
		pizza := r.ints(3*r.between(1, 4), 1, r.pick(5, 1000))
		var eat func(left []int) int
		eat = func(left []int) int {
			best, n := 0, len(left)
			for i := range left {
				var rest []int
				for d := 2; d < n-1; d++ {
					rest = append(rest, left[(i+d)%n])
				}
				best = max(best, left[i]+eat(rest))
			}
			return best
		}
		equal(t, maxSizeSlices(pizza), eat(pizza), pizza)
	}
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 50, func() int { return maxSizeSlices(newRandom().ints(498, 1000, 1000)) }), 166000)
}
