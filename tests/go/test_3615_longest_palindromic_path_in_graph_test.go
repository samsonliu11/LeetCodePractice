package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxLen(3, [][]int{{0, 1}, {1, 2}}, "aba"), 3)
	equal(t, maxLen(3, [][]int{{0, 1}, {0, 2}}, "abc"), 1)
	equal(t, maxLen(4, [][]int{{0, 2}, {0, 3}, {3, 1}}, "bbac"), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 500 {
		n := r.between(1, 7)
		edges, label := r.tree(n), r.text(n, "abc"[:r.between(1, 3)])
		known := map[[2]int]bool{}
		for _, edge := range edges {
			known[[2]int{min(edge[0], edge[1]), max(edge[0], edge[1])}] = true
		}
		for a := range n {
			for b := a + 1; b < n; b++ {
				if !known[[2]int{a, b}] && r.Intn(3) == 0 {
					known[[2]int{a, b}] = true
					edges = append(edges, []int{b, a})
				}
			}
		}
		want := 0
		var walk func(at, used int, text string)
		walk = func(at, used int, text string) {
			mirrored := true
			for i := range text {
				mirrored = mirrored && text[i] == text[len(text)-1-i]
			}
			if mirrored {
				want = max(want, len(text))
			}
			for next := range n {
				if used>>next&1 == 0 && known[[2]int{min(at, next), max(at, next)}] {
					walk(next, used|1<<next, text+label[next:next+1])
				}
			}
		}
		for start := range n {
			walk(start, 1<<start, label[start:start+1])
		}
		equal(t, maxLen(n, edges, label), want, n, edges, label)
	}
}

func TestLarge(t *testing.T) {
	var edges [][]int
	for a := range 14 {
		for b := range a {
			edges = append(edges, []int{a, b})
		}
	}
	equal(t, within(t, 800, func() int { return maxLen(14, edges, strings.Repeat("a", 14)) }), 14)
	equal(t, maxLen(14, edges, "abcdefgabcdefg"), 14)
	equal(t, maxLen(14, edges, "abcdefghijklmn"), 1)
	equal(t, maxLen(14, line(14), "abcdefggfedcba"), 14)
}
