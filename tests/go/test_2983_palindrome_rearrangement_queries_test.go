package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, canMakePalindromeQueries("abcabc", [][]int{{1, 1, 3, 5}, {0, 2, 5, 5}}), []bool{true, true})
	equal(t, canMakePalindromeQueries("abbcdecbba", [][]int{{0, 2, 7, 9}}), []bool{false})
	equal(t, canMakePalindromeQueries("acbcab", [][]int{{1, 2, 4, 5}}), []bool{true})
	equal(t, canMakePalindromeQueries("ab", [][]int{{0, 0, 1, 1}}), []bool{false})
}

// orders returns the distinct rearrangements of a text.
func orders(text string) []string {
	if text == "" {
		return []string{""}
	}
	var result []string
	for i := range text {
		if strings.IndexByte(text, text[i]) == i {
			for _, rest := range orders(text[:i] + text[i+1:]) {
				result = append(result, text[i:i+1]+rest)
			}
		}
	}
	return result
}

func TestRandom(t *testing.T) {
	r := newRandom()
	possible, total := 0, 0
	for range 1500 {
		half := r.between(1, 5)
		left := []byte(r.text(half, []string{"ab", "abc"}[r.Intn(2)]))
		right := []byte(string(left))
		// Shuffling part of a mirrored half makes positive answers common.
		low := r.Intn(half)
		high := r.between(low, half)
		r.Shuffle(high-low, func(i, j int) { right[low+i], right[low+j] = right[low+j], right[low+i] })
		if r.Intn(2) == 0 {
			right[r.Intn(half)] = 'a'
		}
		s := string(left)
		for i := half - 1; i >= 0; i-- {
			s += string(right[i])
		}
		var queries [][]int
		var want []bool
		for range 6 {
			a, c := r.Intn(half), r.between(half, 2*half-1)
			b, d := r.between(a, half-1), r.between(c, 2*half-1)
			queries = append(queries, []int{a, b, c, d})
			mirrored := map[string]bool{}
			for _, middle := range orders(s[c : d+1]) {
				text := []byte(s[half:c] + middle + s[d+1:])
				for i, j := 0, half-1; i < j; i, j = i+1, j-1 {
					text[i], text[j] = text[j], text[i]
				}
				mirrored[string(text)] = true
			}
			found := false
			for _, middle := range orders(s[a : b+1]) {
				found = found || mirrored[s[:a]+middle+s[b+1:half]]
			}
			want = append(want, found)
			total++
			if found {
				possible++
			}
		}
		equal(t, canMakePalindromeQueries(s, queries), want, s, queries)
	}
	ok(t, possible > total/5 && possible < total*4/5, possible, total)
}

func TestLarge(t *testing.T) {
	const n = 100000
	s := strings.Repeat("abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwx", n/50)
	queries := make([][]int, n)
	for i := range queries {
		queries[i] = []int{0, n/2 - 1, n / 2, n - 1}
		if i%2 == 1 {
			queries[i] = []int{0, n/2 - 1, n/2 + i/2, n/2 + i/2}
		}
	}
	// Both halves hold the same letters, so freeing the whole left half always suffices.
	for _, possible := range within(t, 400, func() []bool { return canMakePalindromeQueries(s, queries) }) {
		ok(t, possible)
	}
	for i := range queries {
		queries[i] = []int{1, n/2 - 1, n / 2, n - 2}
	}
	for _, possible := range within(t, 400, func() []bool { return canMakePalindromeQueries(s, queries) }) {
		ok(t, !possible)
	}
}
