package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countPaths(5, [][]int{{1, 2}, {1, 3}, {2, 4}, {2, 5}}), int64(4))
	equal(t, countPaths(6, [][]int{{1, 2}, {1, 3}, {2, 4}, {3, 5}, {3, 6}}), int64(6))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1000; round++ {
		n := r.between(1, 14)
		edges := r.tree(n)
		distance, want := distances(n, edges), int64(0)
		for a := range n {
			for b := range a {
				primes := 0
				for v := range n {
					if distance[a][v]+distance[v][b] == distance[a][b] && slices.Contains([]int{2, 3, 5, 7, 11, 13}, v+1) {
						primes++
					}
				}
				if primes == 1 {
					want++
				}
			}
		}
		equal(t, countPaths(n, shift(edges, 1)), want, edges)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	for _, edges := range [][][]int{line(n), star(n), r.tree(n)} {
		input := shift(edges, 1)
		within(t, 200, func() int64 { return countPaths(n, input) })
	}
	hub := star(n)
	for _, e := range hub {
		e[0] = 2
		if e[1]++; e[1] == 2 {
			e[1] = 1
		}
	}
	// 9592 primes lie below 10^5, so the hub 2 joins 90408 non-primes.
	equal(t, countPaths(n, hub), int64(90408+90408*90407/2))
}
