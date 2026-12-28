package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, stringIndices([]string{"abcd", "bcd", "xbcd"}, []string{"cd", "bcd", "xyz"}), []int{1, 1, 1})
	equal(t, stringIndices([]string{"abcdefgh", "poiuygh", "ghghgh"}, []string{"gh", "acbfgh", "acbfegh"}), []int{2, 0, 2})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		words, queries := make([]string, r.between(1, 7)), make([]string, r.between(1, 5))
		for i := range words {
			words[i] = r.text(r.between(1, 6), "ab")
		}
		for i := range queries {
			queries[i] = r.text(r.between(1, 6), "abc")
		}
		want := make([]int, len(queries))
		for i, q := range queries {
			longest := -1
			for j, w := range words {
				same := 0
				for same < min(len(q), len(w)) && q[len(q)-1-same] == w[len(w)-1-same] {
					same++
				}
				if same > longest || same == longest && len(w) < len(words[want[i]]) {
					longest, want[i] = same, j
				}
			}
		}
		equal(t, stringIndices(words, queries), want, words, queries)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	words := make([]string, 100)
	for i := range words {
		words[i] = r.text(5000, "abcdefghijklmnopqrstuvwxyz")
	}
	got := within(t, 400, func() []int { return stringIndices(words, words) })
	for i, x := range got {
		equal(t, x, i)
	}
	equal(t, stringIndices([]string{"aa", "b"}, []string{"z"}), []int{1})
}
