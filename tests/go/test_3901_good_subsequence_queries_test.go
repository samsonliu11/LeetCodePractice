package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countGoodSubseq([]int{4, 8, 12, 16}, 2, [][]int{{0, 3}, {2, 6}}), 1)
	equal(t, countGoodSubseq([]int{4, 5, 7, 8}, 3, [][]int{{0, 6}, {1, 9}, {2, 3}}), 2)
	equal(t, countGoodSubseq([]int{5, 7, 9}, 2, [][]int{{1, 4}, {2, 8}}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		n, p, top := r.between(2, 9), r.between(1, 4), r.pick(6, 12, 60)
		nums := r.ints(n, 1, top)
		if r.Intn(2) == 0 {
			for i := range nums {
				nums[i] = r.pick(6, 10, 15, 30, 12) * p
			}
		}
		current, want := slices.Clone(nums), 0
		queries := make([][]int, 4)
		for i := range queries {
			queries[i] = []int{r.Intn(n), r.pick(6*p, 10*p, 15*p, r.between(1, top))}
			current[queries[i][0]] = queries[i][1]
			found := 0
			for mask := 1; mask < 1<<n-1; mask++ {
				common := 0
				for d := 1; d <= 60; d++ {
					divides := true
					for j, x := range current {
						divides = divides && (mask>>j&1 == 0 || x%d == 0)
					}
					if divides {
						common = d
					}
				}
				if common == p {
					found = 1
					break
				}
			}
			want += found
		}
		equal(t, countGoodSubseq(nums, p, queries), want, nums, p, queries)
	}
}

func TestSevenElements(t *testing.T) {
	// Every element is needed: each one omits exactly one of the first six primes.
	nums := []int{15015, 10010, 6006, 4290, 2730, 2310}
	equal(t, countGoodSubseq(nums, 1, [][]int{{0, 15015}}), 0)
	equal(t, countGoodSubseq(append(nums, 30030), 1, [][]int{{0, 15015}}), 1)
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 50000
	queries := make([][]int, n)
	for i := range queries {
		queries[i] = []int{r.Intn(n), 46368 - i%2*17711}
	}
	within(t, 500, func() int { return countGoodSubseq(r.ints(n, 1, 50000), 1, queries) })
}
