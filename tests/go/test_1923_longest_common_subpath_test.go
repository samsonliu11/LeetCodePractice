package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, longestCommonSubpath(5, [][]int{{0, 1, 2, 3, 4}, {2, 3, 4}, {4, 0, 1, 2, 3}}), 2)
	equal(t, longestCommonSubpath(3, [][]int{{0}, {1}, {2}}), 0)
	equal(t, longestCommonSubpath(5, [][]int{{0, 1, 2, 3, 4}, {4, 3, 2, 1, 0}}), 1)
}

func randomPath(r random, size, cities int) []int {
	path := []int{r.Intn(cities)}
	for len(path) < size {
		path = append(path, (path[len(path)-1]+r.between(1, cities-1))%cities)
	}
	return path
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		cities, paths := r.between(2, 4), make([][]int, r.between(2, 4))
		for i := range paths {
			paths[i] = randomPath(r, r.between(1, 10), cities)
		}
		want := 0
		for i := range paths[0] {
			for j := i + 1; j <= len(paths[0]); j++ {
				piece, everywhere := paths[0][i:j], true
				for _, path := range paths {
					found := false
					for at := 0; at+len(piece) <= len(path); at++ {
						found = found || slices.Equal(path[at:at+len(piece)], piece)
					}
					everywhere = everywhere && found
				}
				if everywhere {
					want = max(want, len(piece))
				}
			}
		}
		equal(t, longestCommonSubpath(cities, paths), want, cities, paths)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	long := randomPath(r, 50000, 2)
	equal(t, within(t, 1000, func() int { return longestCommonSubpath(2, [][]int{long, long}) }), 50000)
	many := make([][]int, 1000)
	for i := range many {
		many[i] = randomPath(r, 100, 100000)
	}
	within(t, 1000, func() int { return longestCommonSubpath(100000, many) })
	single := make([][]int, 100000)
	for i := range single {
		single[i] = []int{7}
	}
	equal(t, within(t, 1000, func() int { return longestCommonSubpath(8, single) }), 1)
}
