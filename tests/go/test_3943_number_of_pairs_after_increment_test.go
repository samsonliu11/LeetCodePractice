package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numberOfPairs([]int{1, 2}, []int{3, 4}, [][]int{{2, 5}, {1, 0, 0, 2}, {2, 5}}), []int{2, 1})
	equal(t, numberOfPairs([]int{1, 1}, []int{2, 2, 3}, [][]int{{2, 4}, {1, 0, 1, 1}, {2, 4}}), []int{2, 6})
	equal(t, numberOfPairs([]int{2, 5, 8, 4}, []int{1, 3, 8}, [][]int{{2, 9}, {1, 1, 2, 1}, {2, 10}}), []int{1, 0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := range 600 {
		n := r.between(1, 9)
		if round%20 == 0 {
			// Span several blocks.
			n = r.between(250, 800)
		}
		a, b, queries := r.ints(r.between(1, 5), 1, 9), r.ints(n, 1, 9), make([][]int, 20)
		values, want := slices.Clone(b), []int{}
		for i := range queries {
			if r.Intn(2) == 0 {
				x := r.Intn(n)
				y, by := r.between(x, n-1), r.between(1, 5)
				queries[i] = []int{1, x, y, by}
				for j := x; j <= y; j++ {
					values[j] += by
				}
				continue
			}
			total, count := r.between(1, 60), 0
			queries[i] = []int{2, total}
			for _, x := range a {
				for _, y := range values {
					if x+y == total {
						count++
					}
				}
			}
			want = append(want, count)
		}
		equal(t, numberOfPairs(a, b, queries), want, a, b, queries)
	}
}

func TestLarge(t *testing.T) {
	n := 50000
	b, queries := make([]int, n), make([][]int, n)
	for i := range n {
		b[i], queries[i] = 1, []int{2, 100000 + 1 + i/2}
		if i%2 == 1 {
			// Both ends of the range split a block.
			queries[i] = []int{1, 1, n - 2, 1}
		}
	}
	a := []int{100000, 99999, 99998, 99997, 99996}
	got := within(t, 1500, func() []int { return numberOfPairs(a, b, queries) })
	equal(t, got[0], n)
	equal(t, got[len(got)-1], n-2)
	for i := range queries {
		queries[i] = []int{1, 0, n - 1, 100000}
	}
	queries[n-1] = []int{2, 1000000000}
	equal(t, numberOfPairs(a, b, queries), []int{0})
}
