package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxEnvelopes([][]int{{5, 4}, {6, 4}, {6, 7}, {2, 3}}), 3)
	equal(t, maxEnvelopes([][]int{{1, 1}, {1, 1}, {1, 1}}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		envelopes := r.grid(r.between(1, 9), 2, 1, r.pick(3, 8, 100000))
		var nest func(outer []int) int
		nest = func(outer []int) int {
			best := 0
			for _, e := range envelopes {
				if e[0] < outer[0] && e[1] < outer[1] {
					best = max(best, 1+nest(e))
				}
			}
			return best
		}
		equal(t, maxEnvelopes(envelopes), nest([]int{100001, 100001}), envelopes)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	chain, same := make([][]int, n), make([][]int, n)
	for i := range n {
		chain[i], same[i] = []int{n - i, n - i}, []int{5, i + 1}
	}
	equal(t, within(t, 200, func() int { return maxEnvelopes(chain) }), n)
	equal(t, within(t, 200, func() int { return maxEnvelopes(same) }), 1)
	equal(t, chain[0], []int{n, n})
}
