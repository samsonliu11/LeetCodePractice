package solution

import (
	"math"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, findRotateSteps("godding", "gd"), 4)
	equal(t, findRotateSteps("godding", "godding"), 13)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		ring := r.text(r.between(1, 9), "abcd")
		key := r.text(r.between(1, 5), ring)
		// Try every occurrence for every letter.
		var spell func(at int, rest string) int
		spell = func(at int, rest string) int {
			if rest == "" {
				return 0
			}
			best := math.MaxInt
			for i := range len(ring) {
				if ring[i] == rest[0] {
					apart := max(i-at, at-i)
					best = min(best, min(apart, len(ring)-apart)+1+spell(i, rest[1:]))
				}
			}
			return best
		}
		equal(t, findRotateSteps(ring, key), spell(0, key), ring, key)
	}
}

func TestLarge(t *testing.T) {
	ring := strings.Repeat("a", 50) + "b" + strings.Repeat("a", 49)
	equal(t, within(t, 20, func() int { return findRotateSteps(ring, strings.Repeat("ab", 50)) }), 100+49+99)
	equal(t, findRotateSteps("a", strings.Repeat("a", 100)), 100)
}
