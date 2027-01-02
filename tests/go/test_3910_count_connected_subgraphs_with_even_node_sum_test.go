package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, evenSumSubgraphs([]int{1, 0, 1}, [][]int{{0, 1}, {1, 2}}), 2)
	equal(t, evenSumSubgraphs([]int{1}, nil), 0)
	equal(t, evenSumSubgraphs([]int{0}, nil), 1)
	equal(t, evenSumSubgraphs([]int{0, 0, 0}, nil), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(1, 8)
		nums := r.ints(n, 0, 1)
		var edges [][]int
		dense := r.between(0, 10)
		for u := range n {
			for v := u + 1; v < n; v++ {
				if r.Intn(10) < dense {
					edges = append(edges, []int{u, v})
				}
			}
		}
		want := 0
		for set := 1; set < 1<<n; set++ {
			// Merge labels across the edges kept by the set.
			label, sum, groups := make([]int, n), 0, 0
			for v := range n {
				label[v] = v
				sum += set >> v & 1 * nums[v]
				groups += set >> v & 1
			}
			for _, e := range edges {
				a, b := label[e[0]], label[e[1]]
				if set>>e[0]&1 == 1 && set>>e[1]&1 == 1 && a != b {
					groups--
					for v := range n {
						if label[v] == a {
							label[v] = b
						}
					}
				}
			}
			if groups == 1 && sum%2 == 0 {
				want++
			}
		}
		equal(t, evenSumSubgraphs(nums, edges), want, nums, edges)
	}
}

func TestLarge(t *testing.T) {
	const n = 13
	var complete [][]int
	for u := range n {
		for v := u + 1; v < n; v++ {
			complete = append(complete, []int{u, v})
		}
	}
	// Every subset of a complete graph is connected, and a path only has its intervals.
	ones := []int{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
	equal(t, within(t, 50, func() int { return evenSumSubgraphs(make([]int, n), complete) }), 1<<n-1)
	equal(t, within(t, 50, func() int { return evenSumSubgraphs(ones, complete) }), 1<<(n-1)-1)
	equal(t, within(t, 50, func() int { return evenSumSubgraphs(make([]int, n), line(n)) }), n*(n+1)/2)
	// A star needs its hub for any set of two or more.
	equal(t, evenSumSubgraphs(make([]int, n), star(n)), 1<<(n-1)+n-1)
}
