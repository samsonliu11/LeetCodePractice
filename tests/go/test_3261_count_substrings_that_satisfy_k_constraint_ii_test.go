package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countKConstraintSubstrings("0001111", 2, [][]int{{0, 6}}), []int64{26})
	equal(t, countKConstraintSubstrings("010101", 1, [][]int{{0, 5}, {1, 4}, {2, 3}}), []int64{15, 9, 3})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		s := r.text(r.between(1, 12), "01")
		k := r.between(1, max(1, len(s)/2))
		var queries [][]int
		var want []int64
		for a := range s {
			for b := a; b < len(s); b++ {
				queries = append(queries, []int{a, b})
				total := int64(0)
				for i := a; i <= b; i++ {
					for j := i; j <= b; j++ {
						if min(strings.Count(s[i:j+1], "0"), strings.Count(s[i:j+1], "1")) <= k {
							total++
						}
					}
				}
				want = append(want, total)
			}
		}
		equal(t, countKConstraintSubstrings(s, k, queries), want, s, k)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	queries := make([][]int, n)
	for i := range queries {
		queries[i] = []int{0, i}
	}
	got := within(t, 100, func() []int64 { return countKConstraintSubstrings(strings.Repeat("0", n), 1, queries) })
	equal(t, got[n-1], int64(n*(n+1)/2))
	got = within(t, 100, func() []int64 { return countKConstraintSubstrings(strings.Repeat("01", n/2), 1, queries) })
	equal(t, got[n-1], int64(3*n-3))
}
