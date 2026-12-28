package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numSimilarGroups([]string{"tars", "rats", "arts", "star"}), 2)
	equal(t, numSimilarGroups([]string{"omv", "ovm"}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n, m := r.between(1, 8), r.between(1, 6)
		base := []byte(r.text(m, "abc"))
		words := make([]string, n)
		for i := range words {
			r.Shuffle(m, func(a, b int) { base[a], base[b] = base[b], base[a] })
			words[i] = string(base)
		}
		// Flood fill where edges are found by trying every swap.
		seen, want := make([]bool, n), 0
		var visit func(int)
		visit = func(v int) {
			seen[v] = true
			reach := map[string]bool{words[v]: true}
			for a := range m {
				for b := range a {
					w := []byte(words[v])
					w[a], w[b] = w[b], w[a]
					reach[string(w)] = true
				}
			}
			for u := range n {
				if !seen[u] && reach[words[u]] {
					visit(u)
				}
			}
		}
		for v := range n {
			if !seen[v] {
				want++
				visit(v)
			}
		}
		equal(t, numSimilarGroups(words), want, words)
	}
}

func TestLarge(t *testing.T) {
	words := make([]string, 300)
	for i := range words {
		// The marks sit at the end, so every comparison scans the whole word.
		w := []byte(strings.Repeat("a", 300))
		for j := 290; j < 300; j++ {
			w[j] = 'b' + byte(j-290)
		}
		w[290+i%10], w[290+i/10%10] = w[290+i/10%10], w[290+i%10]
		words[i] = string(w)
	}
	equal(t, within(t, 200, func() int { return numSimilarGroups(words) }), 1)
	equal(t, numSimilarGroups([]string{"z"}), 1)
	equal(t, numSimilarGroups([]string{"abcd", "badc", "abcd"}), 2)
}
