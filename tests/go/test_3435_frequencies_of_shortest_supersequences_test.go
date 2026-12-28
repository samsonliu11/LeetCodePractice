package solution

import (
	"fmt"
	"slices"
	"strings"
	"testing"
)

func ordered(rows [][]int) [][]int {
	slices.SortFunc(rows, slices.Compare[[]int])
	return rows
}

func row(counts ...int) []int { return append(counts, make([]int, 26-len(counts))...) }

func TestExamples(t *testing.T) {
	equal(t, ordered(supersequences([]string{"ab", "ba"})), [][]int{row(1, 2), row(2, 1)})
	equal(t, ordered(supersequences([]string{"aa", "ac"})), [][]int{row(2, 0, 1)})
	equal(t, ordered(supersequences([]string{"aa", "bb", "cc"})), [][]int{row(2, 2, 2)})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 300 {
		letters := "abcd"[:r.between(1, 4)]
		var words []string
		for _, a := range letters {
			for _, b := range letters {
				if r.Intn(3) == 0 {
					words = append(words, string(a)+string(b))
				}
			}
		}
		if len(words) == 0 {
			continue
		}
		// Enumerate strings by length until some of them contain every word.
		found := map[string][]int{}
		for size := 1; len(found) == 0; size++ {
			total := 1
			for range size {
				total *= len(letters)
			}
			for code := range total {
				text := make([]byte, size)
				counts := make([]int, 26)
				for i, rest := 0, code; i < size; i, rest = i+1, rest/len(letters) {
					text[i] = letters[rest%len(letters)]
					counts[text[i]-'a']++
				}
				valid := true
				for _, word := range words {
					at := strings.IndexByte(string(text), word[0])
					valid = valid && at >= 0 && strings.IndexByte(string(text[at+1:]), word[1]) >= 0
				}
				if valid {
					found[fmt.Sprint(counts)] = counts
				}
			}
		}
		var want [][]int
		for _, counts := range found {
			want = append(want, counts)
		}
		equal(t, ordered(supersequences(words)), ordered(want), words)
	}
}

func TestLarge(t *testing.T) {
	var all, loops []string
	for a := byte('a'); a <= 'p'; a++ {
		for b := byte('a'); b <= 'p'; b++ {
			all = append(all, string([]byte{a, b}))
			if a != b {
				loops = append(loops, string([]byte{a, b}))
			}
		}
	}
	equal(t, len(within(t, 50, func() [][]int { return supersequences(all) })), 1)
	equal(t, len(within(t, 50, func() [][]int { return supersequences(loops) })), 16)
	var pairs []string
	for a := byte('a'); a <= 'p'; a += 2 {
		pairs = append(pairs, string([]byte{a, a + 1}), string([]byte{a + 1, a}))
	}
	equal(t, len(within(t, 50, func() [][]int { return supersequences(pairs) })), 256)
}
