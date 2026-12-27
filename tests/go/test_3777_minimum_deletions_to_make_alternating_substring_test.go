package solution

import (
	"math/bits"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minDeletions("ABA", [][]int{{2, 1, 2}, {1, 1}, {2, 0, 2}}), []int{0, 2})
	equal(t, minDeletions("ABB", [][]int{{2, 0, 2}, {1, 2}, {2, 0, 2}}), []int{1, 0})
	equal(t, minDeletions("BABA", [][]int{{2, 0, 3}, {1, 1}, {2, 1, 3}}), []int{0, 1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 9)
		s := r.text(n, "AB")
		current, want := []byte(s), []int{}
		var queries [][]int
		for range 10 {
			if r.Intn(2) == 0 {
				i := r.Intn(n)
				current[i] ^= 'A' ^ 'B'
				queries = append(queries, []int{1, i})
				continue
			}
			low := r.Intn(n)
			high := r.between(low, n-1)
			kept := 0
			for mask := range 1 << (high - low + 1) {
				last, valid := byte(0), true
				for i := low; i <= high; i++ {
					if mask>>(i-low)&1 == 1 {
						valid = valid && current[i] != last
						last = current[i]
					}
				}
				if valid {
					kept = max(kept, bits.OnesCount(uint(mask)))
				}
			}
			queries, want = append(queries, []int{2, low, high}), append(want, high-low+1-kept)
		}
		equal(t, minDeletions(s, queries), want, s, queries)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	queries := make([][]int, n)
	for i := range queries {
		queries[i] = []int{2, 0, n - 1}
		if i%2 == 1 {
			queries[i] = []int{1, i}
		}
	}
	got := within(t, 200, func() []int { return minDeletions(strings.Repeat("A", n), queries) })
	equal(t, []int{got[0], got[1], got[n/2-1]}, []int{n - 1, n - 3, 1})
}
