package solution

import (
	"maps"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, checkWays([][]int{{1, 2}, {2, 3}}), 1)
	equal(t, checkWays([][]int{{1, 2}, {2, 3}, {1, 3}}), 2)
	equal(t, checkWays([][]int{{1, 2}, {2, 3}, {2, 4}, {1, 5}}), 0)
}

// ancestry lists the related pairs of a rooted tree, or nil if parent has a cycle.
func ancestry(parent []int) map[[2]int]bool {
	pairs := map[[2]int]bool{}
	for v := range parent {
		steps := 0
		for u := parent[v]; u >= 0; u = parent[u] {
			pairs[[2]int{min(u, v), max(u, v)}] = true
			if steps++; steps > len(parent) {
				return nil
			}
		}
	}
	return pairs
}

func TestRandom(t *testing.T) {
	r := newRandom()
	trees := map[int][]map[[2]int]bool{}
	for n := 2; n <= 5; n++ {
		parent := make([]int, n)
		var assign func(v, roots int)
		assign = func(v, roots int) {
			if v == n {
				if pairs := ancestry(parent); roots == 1 && pairs != nil {
					trees[n] = append(trees[n], pairs)
				}
				return
			}
			for parent[v] = -1; parent[v] < n; parent[v]++ {
				if parent[v] < 0 {
					assign(v+1, roots+1)
				} else if parent[v] != v {
					assign(v+1, roots)
				}
			}
		}
		assign(0, 0)
	}
	seen := map[int]int{}
	for round := 0; round < 1500; round++ {
		n := r.between(2, 5)
		pairs := maps.Clone(trees[n][r.Intn(len(trees[n]))])
		if a, b := r.Intn(n), r.Intn(n); a < b && r.Intn(3) > 0 {
			if pairs[[2]int{a, b}] {
				delete(pairs, [2]int{a, b})
			} else {
				pairs[[2]int{a, b}] = true
			}
		}
		label := r.Perm(500)[:n]
		slices.Sort(label)
		present := map[int]bool{}
		var input [][]int
		for a := range n {
			for b := range n {
				if pairs[[2]int{a, b}] {
					present[a], present[b] = true, true
					input = append(input, []int{label[a] + 1, label[b] + 1})
				}
			}
		}
		if len(present) < n {
			continue
		}
		want := 0
		for _, tree := range trees[n] {
			if maps.Equal(tree, pairs) {
				want = min(2, want+1)
			}
		}
		seen[want]++
		equal(t, checkWays(input), want, input)
	}
	equal(t, len(seen), 3)
}

func TestLarge(t *testing.T) {
	var complete, chain [][]int
	for a := 1; a <= 447; a++ {
		for b := a + 1; b <= 447; b++ {
			complete = append(complete, []int{a, b})
		}
	}
	for v := 2; v <= 500; v++ {
		chain = append(chain, []int{1, v})
	}
	equal(t, within(t, 200, func() int { return checkWays(complete) }), 2)
	equal(t, within(t, 200, func() int { return checkWays(chain) }), 1)
}
