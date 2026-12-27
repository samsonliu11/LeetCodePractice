package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numberOfAlternatingGroups([]int{0, 1, 1, 0, 1}, [][]int{{2, 1, 0}, {1, 4}}), []int{2})
	equal(t, numberOfAlternatingGroups([]int{0, 0, 1, 0, 1, 1}, [][]int{{1, 3}, {2, 3, 0}, {1, 5}}), []int{2, 0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(4, 10)
		colors := r.ints(n, 0, 1)
		if r.Intn(3) == 0 {
			for i := range colors {
				colors[i] = i % 2
			}
		}
		current := slices.Clone(colors)
		var queries [][]int
		want := []int{}
		for range 15 {
			if r.Intn(2) == 0 {
				i, c := r.Intn(n), r.Intn(2)
				queries = append(queries, []int{2, i, c})
				current[i] = c
				continue
			}
			size, count := r.between(3, n-1), 0
			for i := range n {
				good := 1
				for j := i; j < i+size-1; j++ {
					if current[j%n] == current[(j+1)%n] {
						good = 0
					}
				}
				count += good
			}
			queries = append(queries, []int{1, size})
			want = append(want, count)
		}
		equal(t, numberOfAlternatingGroups(colors, queries), want, colors, queries)
	}
}

func TestLarge(t *testing.T) {
	const n = 50000
	colors, queries := make([]int, n), make([][]int, n)
	for i := range colors {
		colors[i] = i % 2
		queries[i] = []int{1, n - 1}
		if i%2 == 1 {
			queries[i] = []int{2, i, i / 2 % 2}
		}
	}
	equal(t, within(t, 300, func() []int { return numberOfAlternatingGroups(colors, queries) })[0], n)
}
