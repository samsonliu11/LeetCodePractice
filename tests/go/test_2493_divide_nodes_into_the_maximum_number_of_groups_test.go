package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, magnificentSets(6, [][]int{{1, 2}, {1, 4}, {1, 5}, {2, 6}, {2, 3}, {4, 6}}), 4)
	equal(t, magnificentSets(3, [][]int{{1, 2}, {2, 3}, {3, 1}}), -1)
}

func bruteGroups(n int, edges [][]int) int {
	group, best := make([]int, n+1), -1
	var assign func(v int)
	assign = func(v int) {
		if v > n {
			used, top := 0, 0
			for _, g := range group[1:] {
				used |= 1 << g
				top = max(top, g)
			}
			if used == 1<<(top+1)-2 {
				best = max(best, top)
			}
			return
		}
		for group[v] = 1; group[v] <= n; group[v]++ {
			valid := true
			for _, e := range edges {
				if max(e[0], e[1]) == v {
					d := group[e[0]] - group[e[1]]
					valid = valid && d*d == 1
				}
			}
			if valid {
				assign(v + 1)
			}
		}
		group[v] = 0
	}
	assign(1)
	return best
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 500; round++ {
		n := r.between(2, 6)
		side := r.ints(n+1, 0, 1)
		var edges [][]int
		for a := 1; a <= n; a++ {
			for b := 1; b < a; b++ {
				if side[a] != side[b] && r.Intn(3) > 0 || r.Intn(20) == 0 {
					edges = append(edges, []int{a, b})
				}
			}
		}
		if len(edges) > 0 {
			equal(t, magnificentSets(n, edges), bruteGroups(n, edges), n, edges)
		}
	}
}

func TestLarge(t *testing.T) {
	var path, dense [][]int
	for v := 1; v < 500; v++ {
		path = append(path, []int{v, v + 1})
	}
	for a := 1; a <= 250; a++ {
		for b := 251; b <= 290; b++ {
			dense = append(dense, []int{a, b})
		}
	}
	equal(t, within(t, 500, func() int { return magnificentSets(500, path) }), 500)
	equal(t, within(t, 500, func() int { return magnificentSets(500, dense) }), 3+210)
}
