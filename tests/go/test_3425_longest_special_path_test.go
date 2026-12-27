package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, longestSpecialPath([][]int{{0, 1, 2}, {1, 2, 3}, {1, 3, 5}, {1, 4, 4}, {2, 5, 6}}, []int{2, 1, 2, 1, 3, 1}), []int{6, 2})
	equal(t, longestSpecialPath([][]int{{1, 0, 8}}, []int{2, 2}), []int{0, 1})
}

func weighted(r random, edges [][]int, low, high int) [][]int {
	result := make([][]int, len(edges))
	for i, e := range edges {
		result[i] = []int{e[0], e[1], r.between(low, high)}
	}
	return result
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(2, 12)
		edges, nums := weighted(r, r.tree(n), 1, r.pick(1, 3, 1000)), r.ints(n, 0, r.between(0, 8))
		best := []int{0, 1}
		var descend func(v, from, length int, used []int)
		descend = func(v, from, length int, used []int) {
			if slices.Contains(used, nums[v]) {
				return
			}
			used = append(slices.Clone(used), nums[v])
			if length > best[0] || length == best[0] && len(used) < best[1] {
				best = []int{length, len(used)}
			}
			for _, e := range edges {
				for side := range 2 {
					if e[side] == v && e[1-side] != from {
						descend(e[1-side], v, length+e[2], used)
					}
				}
			}
		}
		var start func(v, from int)
		start = func(v, from int) {
			descend(v, from, 0, nil)
			for _, e := range edges {
				for side := range 2 {
					if e[side] == v && e[1-side] != from {
						start(e[1-side], v)
					}
				}
			}
		}
		start(0, -1)
		equal(t, longestSpecialPath(edges, nums), best, edges, nums)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 50000
	unique := make([]int, n)
	for i := range unique {
		unique[i] = i + 1
	}
	path := weighted(r, line(n), 1000, 1000)
	equal(t, within(t, 200, func() []int { return longestSpecialPath(path, unique) }), []int{49999000, n})
	equal(t, within(t, 200, func() []int { return longestSpecialPath(path, make([]int, n)) }), []int{0, 1})
}
