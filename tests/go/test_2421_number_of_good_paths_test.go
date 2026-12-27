package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numberOfGoodPaths([]int{1, 3, 2, 1, 3}, [][]int{{0, 1}, {0, 2}, {2, 3}, {2, 4}}), 6)
	equal(t, numberOfGoodPaths([]int{1, 1, 2, 2, 3}, [][]int{{0, 1}, {1, 2}, {2, 3}, {2, 4}}), 7)
	equal(t, numberOfGoodPaths([]int{1}, [][]int{}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 10)
		vals, edges := r.ints(n, 0, r.between(0, 4)), r.tree(n)
		distance, want := distances(n, edges), 0
		for a := range n {
			for b := a; b < n; b++ {
				good := vals[a] == vals[b]
				for v := range n {
					good = good && (distance[a][v]+distance[v][b] != distance[a][b] || vals[v] <= vals[a])
				}
				if good {
					want++
				}
			}
		}
		equal(t, numberOfGoodPaths(vals, edges), want, vals, edges)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 30000
	same := r.ints(n, 7, 7)
	for _, edges := range [][][]int{line(n), star(n), r.tree(n)} {
		equal(t, within(t, 300, func() int { return numberOfGoodPaths(same, edges) }), n*(n+1)/2)
	}
	up := make([]int, n)
	for i := range up {
		up[i] = i
	}
	equal(t, within(t, 300, func() int { return numberOfGoodPaths(up, line(n)) }), n)
}
