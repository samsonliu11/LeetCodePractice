package solution

import (
	"math/bits"
	"testing"
)

func normalized(groups [][]int) [][]int {
	return [][]int{sorted(groups[0]), sorted(groups[1])}
}

func TestExamples(t *testing.T) {
	equal(t, normalized(findCriticalAndPseudoCriticalEdges(5, [][]int{{0, 1, 1}, {1, 2, 1}, {2, 3, 2}, {0, 3, 2}, {0, 4, 3}, {3, 4, 3}, {1, 4, 6}})), [][]int{{0, 1}, {2, 3, 4, 5}})
	equal(t, normalized(findCriticalAndPseudoCriticalEdges(4, [][]int{{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {0, 3, 1}})), [][]int{{}, {0, 1, 2, 3}})
}

// enumerate inspects every spanning tree.
func enumerate(n int, edges [][]int) [][]int {
	best, trees := 1<<30, 0
	uses := make([]int, len(edges))
	for mask := range 1 << len(edges) {
		if bits.OnesCount(uint(mask)) != n-1 {
			continue
		}
		label, weight := make([]int, n), 0
		for v := range label {
			label[v] = v
		}
		acyclic := true
		for i, e := range edges {
			if mask>>i&1 == 0 {
				continue
			}
			a, b := label[e[0]], label[e[1]]
			acyclic = acyclic && a != b
			weight += e[2]
			for v := range label {
				if label[v] == a {
					label[v] = b
				}
			}
		}
		if !acyclic || weight > best {
			continue
		}
		if weight < best {
			best, trees = weight, 0
			clear(uses)
		}
		trees++
		for i := range edges {
			uses[i] += mask >> i & 1
		}
	}
	result := [][]int{{}, {}}
	for i, count := range uses {
		if count == trees {
			result[0] = append(result[0], i)
		} else if count > 0 {
			result[1] = append(result[1], i)
		}
	}
	return result
}

func randomEdges(r random, n, extra, weights int) [][]int {
	used := map[[2]int]bool{}
	var edges [][]int
	add := func(a, b int) {
		if a > b {
			a, b = b, a
		}
		if a != b && !used[[2]int{a, b}] {
			used[[2]int{a, b}] = true
			edges = append(edges, []int{a, b, r.between(1, weights)})
		}
	}
	for _, e := range r.tree(n) {
		add(e[0], e[1])
	}
	for range extra {
		add(r.Intn(n), r.Intn(n))
	}
	r.Shuffle(len(edges), func(i, j int) { edges[i], edges[j] = edges[j], edges[i] })
	return edges
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 600; round++ {
		n := r.between(2, 6)
		edges := randomEdges(r, n, r.between(0, 6), r.between(1, 5))
		equal(t, normalized(findCriticalAndPseudoCriticalEdges(n, edges)), enumerate(n, edges), n, edges)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, weights := range []int{1, 3, 1000} {
		edges := randomEdges(r, 100, 101, weights)
		got := within(t, 200, func() [][]int { return findCriticalAndPseudoCriticalEdges(100, edges) })
		ok(t, len(got[0]) <= 99 && len(got[0])+len(got[1]) >= 99)
	}
}
