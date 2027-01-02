package solution

import "testing"

func TestExamples(t *testing.T) {
	edges := [][]int{{0, 1, 1}, {1, 2, 3}, {1, 3, 1}, {2, 4, 6}, {4, 7, 2}, {3, 5, 2}, {3, 6, 5}, {6, 8, 3}}
	equal(t, longestSpecialPath(edges, []int{1, 1, 0, 3, 1, 2, 1, 1, 0}), []int{9, 3})
	equal(t, longestSpecialPath([][]int{{1, 0, 3}, {0, 2, 4}, {0, 3, 5}}, []int{1, 1, 0, 2}), []int{5, 2})
	equal(t, longestSpecialPath([][]int{{0, 1, 4}, {1, 2, 4}}, []int{0, 0, 0}), []int{4, 2})
}

func weigh(r random, edges [][]int, low, high int) [][]int {
	for i := range edges {
		edges[i] = append(edges[i], r.between(low, high))
	}
	return edges
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 6000 {
		n := r.between(2, 14)
		edges := weigh(r, r.tree(n), 1, r.pick(1, 3, 1000))
		nums := r.ints(n, 0, r.pick(0, 2, 5, 12))
		length, nodes := 0, 1
		// Walk down from every node, where parents are fixed by the root at 0.
		parent := make([]int, n)
		var orient func(v, from int)
		orient = func(v, from int) {
			parent[v] = from
			for _, e := range edges {
				for side := range 2 {
					if e[side] == v && e[1-side] != from {
						orient(e[1-side], v)
					}
				}
			}
		}
		orient(0, -1)
		var walk func(v, distance int, path []int)
		walk = func(v, distance int, path []int) {
			path = append(path, nums[v])
			repeats := 0
			for i := range path {
				for j := range i {
					if path[i] == path[j] {
						repeats++
					}
				}
			}
			// A value seen three times would repeat in three pairs.
			if repeats > 1 {
				return
			}
			if distance > length || distance == length && len(path) < nodes {
				length, nodes = distance, len(path)
			}
			for _, e := range edges {
				for side := range 2 {
					if e[side] == v && parent[e[1-side]] == v {
						walk(e[1-side], distance+e[2], path)
					}
				}
			}
		}
		for v := range n {
			walk(v, 0, nil)
		}
		equal(t, longestSpecialPath(edges, nums), []int{length, nodes}, edges, nums)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 50000
	distinct := make([]int, n)
	for i := range distinct {
		distinct[i] = i
	}
	deep := weigh(r, line(n), 1000, 1000)
	equal(t, within(t, 250, func() []int { return longestSpecialPath(deep, distinct) }), []int{(n - 1) * 1000, n})
	equal(t, within(t, 250, func() []int { return longestSpecialPath(deep, make([]int, n)) }), []int{1000, 2})
	wide := weigh(r, star(n), 1000, 1000)
	equal(t, within(t, 250, func() []int { return longestSpecialPath(wide, distinct) }), []int{1000, 2})
	mixed := weigh(r, r.tree(n), 1, 1000)
	within(t, 250, func() []int { return longestSpecialPath(mixed, r.ints(n, 0, 50000)) })
}
