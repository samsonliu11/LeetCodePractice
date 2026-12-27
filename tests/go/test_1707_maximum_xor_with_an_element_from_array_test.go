package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximizeXor([]int{0, 1, 2, 3, 4}, [][]int{{3, 1}, {1, 3}, {5, 6}}), []int{3, 3, 7})
	equal(t, maximizeXor([]int{5, 2, 4, 6, 6, 3}, [][]int{{12, 4}, {8, 1}, {6, 3}}), []int{15, -1, 5})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		top := r.pick(3, 20, 1000000000)
		nums, queries := r.ints(r.between(1, 10), 0, top), r.grid(8, 2, 0, top)
		want := make([]int, len(queries))
		for i, q := range queries {
			want[i] = -1
			for _, x := range nums {
				if x <= q[1] {
					want[i] = max(want[i], x^q[0])
				}
			}
		}
		kept := slices.Clone(nums)
		equal(t, maximizeXor(nums, queries), want, nums, queries)
		equal(t, nums, kept)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums, queries := r.ints(100000, 0, 1000000000), r.grid(100000, 2, 0, 1000000000)
	within(t, 500, func() []int { return maximizeXor(nums, queries) })
	equal(t, maximizeXor([]int{1000000000}, [][]int{{0, 999999999}, {0, 1000000000}}), []int{-1, 1000000000})
}
