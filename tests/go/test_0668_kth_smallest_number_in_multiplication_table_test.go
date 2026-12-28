package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, findKthNumber(3, 3, 5), 3)
	equal(t, findKthNumber(2, 3, 6), 6)
}

func TestExhaustive(t *testing.T) {
	for m := 1; m <= 9; m++ {
		for n := 1; n <= 9; n++ {
			var all []int
			for i := 1; i <= m; i++ {
				for j := 1; j <= n; j++ {
					all = append(all, i*j)
				}
			}
			slices.Sort(all)
			for i, want := range all {
				equal(t, findKthNumber(m, n, i+1), want, m, n, i+1)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	n := 30000
	equal(t, within(t, 50, func() int { return findKthNumber(n, n, n*n) }), n*n)
	equal(t, findKthNumber(n, n, 1), 1)
	equal(t, findKthNumber(n, n, n*n-2), n*(n-1))
	equal(t, findKthNumber(1, n, 777), 777)
}
