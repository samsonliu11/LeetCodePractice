package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maximumInvitations([]int{2, 2, 1, 2}), 3)
	equal(t, maximumInvitations([]int{1, 2, 0}), 3)
	equal(t, maximumInvitations([]int{3, 0, 1, 4, 1}), 4)
}

func seating(favorite []int) int {
	n, best := len(favorite), 0
	used := make([]bool, n)
	var table []int
	var extend func()
	extend = func() {
		size := len(table)
		valid := size > best
		for i, v := range table {
			valid = valid && (table[(i+1)%size] == favorite[v] || table[(i+size-1)%size] == favorite[v])
		}
		if valid {
			best = size
		}
		for v := range n {
			if !used[v] {
				used[v] = true
				table = append(table, v)
				extend()
				table = table[:size]
				used[v] = false
			}
		}
	}
	extend()
	return best
}

func randomFavorites(r random, n int) []int {
	favorite := make([]int, n)
	for v := range favorite {
		favorite[v] = (v + r.between(1, n-1)) % n
	}
	return favorite
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 500; round++ {
		favorite := randomFavorites(r, r.between(2, 7))
		equal(t, maximumInvitations(favorite), seating(favorite), favorite)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	cycle, pairs, path := make([]int, n), make([]int, n), make([]int, n)
	for v := range n {
		cycle[v] = (v + 1) % n
		pairs[v] = v ^ 1
		path[v] = max(v-1, 0)
	}
	path[0] = 1
	for _, favorite := range [][]int{cycle, pairs, path} {
		equal(t, within(t, 100, func() int { return maximumInvitations(favorite) }), n)
	}
	favorite := randomFavorites(newRandom(), n)
	within(t, 100, func() int { return maximumInvitations(favorite) })
}
