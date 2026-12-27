package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxStability(3, [][]int{{0, 1, 2, 1}, {1, 2, 3, 0}}, 1), 2)
	equal(t, maxStability(3, [][]int{{0, 1, 4, 0}, {1, 2, 3, 0}, {0, 2, 1, 0}}, 2), 6)
	equal(t, maxStability(3, [][]int{{0, 1, 1, 1}, {1, 2, 1, 1}, {2, 0, 1, 1}}, 0), -1)
}

func randomLinks(r random, n, count, top, mustPercent int) [][]int {
	used := map[[2]int]bool{}
	var edges [][]int
	add := func(a, b int) {
		if a != b && !used[[2]int{a, b}] {
			used[[2]int{a, b}], used[[2]int{b, a}] = true, true
			must := 0
			if r.Intn(100) < mustPercent {
				must = 1
			}
			edges = append(edges, []int{a, b, r.between(1, top), must})
		}
	}
	if r.Intn(5) > 0 {
		for _, e := range r.tree(n) {
			add(e[0], e[1])
		}
	}
	for len(edges) < count {
		add(r.Intn(n), r.Intn(n))
	}
	return edges
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1000; round++ {
		n := r.between(2, 5)
		edges := randomLinks(r, n, r.between(1, n*(n-1)/2), r.pick(3, 12), r.between(0, 40))
		k := r.between(0, n)
		want := -1
		for mask := range 1 << len(edges) {
			if bits.OnesCount(uint(mask)) != n-1 {
				continue
			}
			label := r.ints(n, 0, 0)
			for v := range label {
				label[v] = v
			}
			valid := true
			var strengths []int
			lowest := 1 << 30
			for i, e := range edges {
				if mask>>i&1 == 0 {
					valid = valid && e[3] == 0
					continue
				}
				a, b := label[e[0]], label[e[1]]
				valid = valid && a != b
				for v := range label {
					if label[v] == a {
						label[v] = b
					}
				}
				if e[3] == 1 {
					lowest = min(lowest, e[2])
				} else {
					strengths = append(strengths, e[2])
				}
			}
			if !valid {
				continue
			}
			for upgrade := range 1 << len(strengths) {
				if bits.OnesCount(uint(upgrade)) <= k {
					score := lowest
					for i, s := range strengths {
						score = min(score, s<<(upgrade>>i&1))
					}
					want = max(want, score)
				}
			}
		}
		equal(t, maxStability(n, edges, k), want, n, edges, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, n := range []int{500, 50000, 100000} {
		edges := randomLinks(r, n, min(100000, n*(n-1)/2), 100000, 0)
		within(t, 1000, func() int { return maxStability(n, edges, n/3) })
	}
}
