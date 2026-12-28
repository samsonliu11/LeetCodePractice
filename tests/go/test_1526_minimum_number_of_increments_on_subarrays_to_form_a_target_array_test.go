package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minNumberOperations([]int{1, 2, 3, 2, 1}), 3)
	equal(t, minNumberOperations([]int{3, 1, 1, 2}), 4)
	equal(t, minNumberOperations([]int{3, 1, 5, 4, 2}), 7)
}

// layers removes the common minimum of a block, then splits the block at it.
func layers(target []int, base int) int {
	if len(target) == 0 {
		return 0
	}
	low := slices.Min(target)
	at := slices.Index(target, low)
	return low - base + layers(target[:at], low) + layers(target[at+1:], low)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		target := r.ints(r.between(1, 15), 1, r.pick(3, 10, 100000))
		equal(t, minNumberOperations(target), layers(target, 0), target)
	}
}

func TestLarge(t *testing.T) {
	target := make([]int, 100000)
	for i := range target {
		target[i] = 1 + i%2*42948
	}
	equal(t, within(t, 20, func() int { return minNumberOperations(target) }), 1+50000*42948)
	equal(t, minNumberOperations([]int{100000}), 100000)
}
