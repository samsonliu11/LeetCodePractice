package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxActiveSectionsAfterTrade("01", [][]int{{0, 1}}), []int{1})
	equal(t, maxActiveSectionsAfterTrade("0100", [][]int{{0, 3}, {0, 2}, {1, 3}, {2, 3}}), []int{4, 3, 1, 1})
	equal(t, maxActiveSectionsAfterTrade("1000100", [][]int{{1, 5}, {0, 6}, {0, 4}}), []int{6, 7, 2})
	equal(t, maxActiveSectionsAfterTrade("01010", [][]int{{0, 3}, {1, 4}, {1, 3}}), []int{4, 4, 2})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 500; round++ {
		n := r.between(1, 14)
		s := r.text(n, []string{"01", "0001", "0111"}[r.Intn(3)])
		var queries [][]int
		var want []int
		for low := range n {
			for high := low; high < n; high++ {
				text := "1" + s[low:high+1] + "1"
				best := strings.Count(text, "1")
				// Apply every legal trade literally.
				for a := 1; a < len(text)-1; a++ {
					for b := a; b < len(text)-1; b++ {
						if text[a-1] != '0' || text[b+1] != '0' || strings.Contains(text[a:b+1], "0") {
							continue
						}
						cleared := text[:a] + strings.Repeat("0", b-a+1) + text[b+1:]
						for _, zeros := range strings.Split(cleared, "1") {
							best = max(best, strings.Count(cleared, "1")+len(zeros))
						}
					}
				}
				queries = append(queries, []int{low, high})
				want = append(want, best-2+strings.Count(s[:low]+s[high+1:], "1"))
			}
		}
		equal(t, maxActiveSectionsAfterTrade(s, queries), want, s)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	queries := make([][]int, n)
	for i := range queries {
		low := r.Intn(n)
		queries[i] = []int{low, r.between(low, n-1)}
	}
	queries[0] = []int{0, n - 1}
	equal(t, within(t, 300, func() []int { return maxActiveSectionsAfterTrade(strings.Repeat("01", n/2), queries) })[0], n/2+2)
	within(t, 300, func() []int { return maxActiveSectionsAfterTrade(r.text(n, "01"), queries) })
}
