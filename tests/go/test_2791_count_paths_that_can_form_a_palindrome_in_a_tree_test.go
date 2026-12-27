package solution

import (
	"slices"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countPalindromePaths([]int{-1, 0, 0, 1, 1, 2}, "acaabc"), int64(8))
	equal(t, countPalindromePaths([]int{-1, 0, 0, 0, 0}, "aaaaa"), int64(10))
}

func randomParents(r random, n int) []int {
	label := r.Perm(n)
	at := slices.Index(label, 0)
	label[0], label[at] = label[at], label[0]
	parent := make([]int, n)
	parent[0] = -1
	for i := 1; i < n; i++ {
		parent[label[i]] = label[r.Intn(i)]
	}
	return parent
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 9)
		parent, s := randomParents(r, n), r.text(n, "abcz"[:r.between(1, 4)])
		var edges [][]int
		for v := 1; v < n; v++ {
			edges = append(edges, []int{v, parent[v]})
		}
		distance, want := distances(n, edges), int64(0)
		for a := range n {
			for b := a + 1; b < n; b++ {
				letters := map[byte]int{}
				for _, e := range edges {
					// An edge lies on the path when its ends sit on opposite sides.
					u, v := e[0], e[1]
					if min(distance[a][u]+distance[v][b], distance[a][v]+distance[u][b])+1 == distance[a][b] {
						letters[s[u]]++
					}
				}
				odd := 0
				for _, c := range letters {
					odd += c % 2
				}
				if odd < 2 {
					want++
				}
			}
		}
		equal(t, countPalindromePaths(parent, s), want, parent, s)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	path := make([]int, n)
	for v := range path {
		path[v] = v - 1
	}
	equal(t, within(t, 1000, func() int64 { return countPalindromePaths(path, strings.Repeat("a", n)) }), int64(n)*(n-1)/2)
	s := r.text(n, "abcdefghijklmnopqrstuvwxyz")
	within(t, 1500, func() int64 { return countPalindromePaths(path, s) })
}
