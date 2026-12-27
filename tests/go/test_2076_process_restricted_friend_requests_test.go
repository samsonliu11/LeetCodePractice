package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, friendRequests(3, [][]int{{0, 1}}, [][]int{{0, 2}, {2, 1}}), []bool{true, false})
	equal(t, friendRequests(3, [][]int{{0, 1}}, [][]int{{1, 2}, {0, 2}}), []bool{true, false})
	equal(t, friendRequests(5, [][]int{{0, 1}, {1, 2}, {2, 3}}, [][]int{{0, 4}, {1, 2}, {3, 1}, {3, 4}}), []bool{true, false, true, false})
}

func randomPairs(r random, n, count int) [][]int {
	pairs := make([][]int, count)
	for i := range pairs {
		p := r.Perm(n)
		pairs[i] = []int{p[0], p[1]}
	}
	return pairs
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(2, 8)
		restrictions, requests := randomPairs(r, n, r.between(0, 6)), randomPairs(r, n, r.between(1, 12))
		group := make([]int, n)
		for v := range group {
			group[v] = v
		}
		want := make([]bool, len(requests))
		for i, q := range requests {
			merged := slices.Clone(group)
			for v := range merged {
				if merged[v] == group[q[0]] {
					merged[v] = group[q[1]]
				}
			}
			want[i] = true
			for _, p := range restrictions {
				want[i] = want[i] && merged[p[0]] != merged[p[1]]
			}
			if want[i] {
				group = merged
			}
		}
		equal(t, friendRequests(n, restrictions, requests), want, n, restrictions, requests)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	restrictions, requests := randomPairs(r, 1000, 1000), randomPairs(r, 1000, 1000)
	within(t, 500, func() []bool { return friendRequests(1000, restrictions, requests) })
}
