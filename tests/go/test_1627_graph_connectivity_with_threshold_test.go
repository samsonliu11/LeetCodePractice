package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, areConnected(6, 2, [][]int{{1, 4}, {2, 5}, {3, 6}}), []bool{false, false, true})
	equal(t, areConnected(6, 0, [][]int{{4, 5}, {3, 4}, {3, 2}, {2, 6}, {1, 3}}), []bool{true, true, true, true, true})
	equal(t, areConnected(5, 1, [][]int{{4, 5}, {4, 5}, {3, 2}, {2, 3}, {3, 4}}), []bool{false, false, false, false, false})
}

func TestExhaustive(t *testing.T) {
	for n := 2; n <= 24; n++ {
		for threshold := 0; threshold <= n; threshold++ {
			reach := make([][]bool, n+1)
			for a := range reach {
				reach[a] = make([]bool, n+1)
				for b := range reach {
					for z := threshold + 1; z <= n; z++ {
						reach[a][b] = reach[a][b] || a > 0 && b > 0 && a%z == 0 && b%z == 0
					}
				}
			}
			for k := range reach {
				for a := range reach {
					for b := range reach {
						reach[a][b] = reach[a][b] || reach[a][k] && reach[k][b]
					}
				}
			}
			var queries [][]int
			var want []bool
			for a := 1; a <= n; a++ {
				for b := 1; b <= n; b++ {
					if a != b {
						queries = append(queries, []int{a, b})
						want = append(want, reach[a][b])
					}
				}
			}
			equal(t, areConnected(n, threshold, queries), want, n, threshold)
		}
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	queries := make([][]int, 100000)
	for i := range queries {
		a := r.between(1, 9999)
		queries[i] = []int{a, r.between(a+1, 10000)}
	}
	for _, threshold := range []int{0, 1, 100, 10000} {
		got := within(t, 1000, func() []bool { return areConnected(10000, threshold, queries) })
		if threshold == 0 || threshold == 10000 {
			ok(t, !slices.Contains(got, threshold != 0))
		}
	}
}
