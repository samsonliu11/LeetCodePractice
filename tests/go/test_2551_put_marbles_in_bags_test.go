package solution

import (
	"math"
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, putMarbles([]int{1, 3, 5, 1}, 2), int64(4))
	equal(t, putMarbles([]int{1, 3}, 2), int64(0))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(1, 10)
		weights, k := r.ints(n, 1, r.pick(4, 1000000000)), r.between(1, n)
		low, high := math.MaxInt, 0
		for mask := range 1 << (n - 1) {
			if bits.OnesCount(uint(mask)) != k-1 {
				continue
			}
			score, first := 0, 0
			for i := range n {
				if i == n-1 || mask>>i&1 == 1 {
					score += weights[first] + weights[i]
					first = i + 1
				}
			}
			low, high = min(low, score), max(high, score)
		}
		equal(t, putMarbles(weights, k), int64(high-low), weights, k)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	weights := make([]int, n)
	for i := range weights {
		weights[i] = 1
		if i >= n/2 {
			weights[i] = 1000000000
		}
	}
	equal(t, within(t, 100, func() int64 { return putMarbles(weights, n/2) }), int64((n/2-1)*1999999998))
	equal(t, putMarbles(weights, n), int64(0))
	equal(t, putMarbles(weights, 1), int64(0))
}
