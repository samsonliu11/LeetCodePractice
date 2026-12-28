package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, isPossible(5, [][]int{{1, 2}, {2, 3}, {3, 4}, {4, 2}, {1, 4}, {2, 5}}), true)
	equal(t, isPossible(4, [][]int{{1, 2}, {3, 4}}), true)
	equal(t, isPossible(4, [][]int{{1, 2}, {1, 3}, {1, 4}}), false)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		n, density := r.between(3, 7), r.between(1, 5)
		var edges, missing [][]int
		for a := 1; a <= n; a++ {
			for b := 1; b < a; b++ {
				if r.Intn(6) <= density {
					edges = append(edges, []int{a, b})
				} else {
					missing = append(missing, []int{a, b})
				}
			}
		}
		if len(edges) < 2 {
			continue
		}
		mask := 0
		for _, e := range edges {
			mask ^= 1<<e[0] ^ 1<<e[1]
		}
		want := mask == 0
		for i, e := range missing {
			one := mask ^ 1<<e[0] ^ 1<<e[1]
			want = want || one == 0
			for _, f := range missing[:i] {
				want = want || one^1<<f[0]^1<<f[1] == 0
			}
		}
		equal(t, isPossible(n, edges), want, n, edges)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	path := shift(line(n), 1)
	equal(t, within(t, 50, func() bool { return isPossible(n, path) }), true)
	equal(t, within(t, 50, func() bool { return isPossible(n, shift(star(n), 1)) }), false)
	// Vertices 1 and 2 are adjacent and one of them touches every other vertex.
	hub := [][]int{{1, 2}}
	for v := 3; v <= n-1; v++ {
		hub = append(hub, []int{1 + v%2, v})
	}
	equal(t, isPossible(n, hub), false)
}
