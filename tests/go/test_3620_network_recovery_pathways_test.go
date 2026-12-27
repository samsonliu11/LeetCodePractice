package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, findMaxPathScore([][]int{{0, 1, 5}, {1, 3, 10}, {0, 2, 3}, {2, 3, 4}}, []bool{true, true, true, true}, int64(10)), 3)
	equal(t, findMaxPathScore([][]int{{0, 1, 7}, {1, 4, 5}, {0, 2, 6}, {2, 3, 6}, {3, 4, 2}, {2, 4, 6}}, []bool{true, true, true, false, true}, int64(12)), 6)
}

func randomRoutes(r random, n, count, top int) [][]int {
	label := r.Perm(n)
	for i, v := range label {
		if v == 0 {
			label[0], label[i] = label[i], label[0]
		}
	}
	for i, v := range label {
		if v == n-1 {
			label[n-1], label[i] = label[i], label[n-1]
		}
	}
	used := map[[2]int]bool{}
	edges := [][]int{}
	for range count {
		a, b := r.Intn(n), r.Intn(n)
		if a < b && !used[[2]int{a, b}] {
			used[[2]int{a, b}] = true
			edges = append(edges, []int{label[a], label[b], r.between(0, top)})
		}
	}
	return edges
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		n := r.between(2, 8)
		edges := randomRoutes(r, n, r.between(0, 40), 9)
		online := make([]bool, n)
		for v := range online {
			online[v] = v == 0 || v == n-1 || r.Intn(5) > 0
		}
		k := r.between(0, 30)
		want := -1
		var walk func(v, total, lowest int)
		walk = func(v, total, lowest int) {
			if !online[v] || total > k {
				return
			}
			if v == n-1 {
				want = max(want, lowest)
				return
			}
			for _, e := range edges {
				if e[0] == v {
					walk(e[1], total+e[2], min(lowest, e[2]))
				}
			}
		}
		walk(0, 0, 1<<30)
		equal(t, findMaxPathScore(edges, online, int64(k)), want, edges, online, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 50000
	online := make([]bool, n)
	path := make([][]int, 0, n)
	for v := range online {
		online[v] = true
		if v > 0 {
			path = append(path, []int{v - 1, v, 1000000000})
		}
	}
	equal(t, within(t, 1000, func() int { return findMaxPathScore(path, online, 50000000000000) }), 1000000000)
	equal(t, within(t, 1000, func() int { return findMaxPathScore(path, online, 49998999999999) }), -1)
	edges := randomRoutes(r, n, 200000, 1000000000)
	within(t, 1000, func() int { return findMaxPathScore(edges, online, 5000000000) })
}
