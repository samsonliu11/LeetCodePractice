package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxScoreWords([]string{"dog", "cat", "dad", "good"}, []byte{'a', 'a', 'c', 'd', 'd', 'd', 'g', 'o', 'o'}, []int{1, 0, 9, 5, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}), 23)
	equal(t, maxScoreWords([]string{"xxxz", "ax", "bx", "cx"}, []byte{'z', 'a', 'b', 'c', 'x', 'x', 'x'}, []int{4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 10}), 27)
	equal(t, maxScoreWords([]string{"leetcode"}, []byte{'l', 'e', 't', 'c', 'o', 'd'}, []int{0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1000 {
		words := make([]string, r.between(1, 7))
		for i := range words {
			words[i] = r.text(r.between(1, 4), "abcz")
		}
		letters, score := []byte(r.text(r.between(1, 14), "abcz")), r.ints(26, 0, 10)
		want := 0
		for mask := range 1 << len(words) {
			joined := ""
			for i, word := range words {
				if mask>>i&1 == 1 {
					joined += word
				}
			}
			total, fits := 0, true
			for _, c := range joined {
				total += score[c-'a']
				fits = fits && strings.Count(joined, string(c)) <= strings.Count(string(letters), string(c))
			}
			if fits {
				want = max(want, total)
			}
		}
		equal(t, maxScoreWords(words, letters, score), want, words, string(letters), score)
	}
}

func TestLarge(t *testing.T) {
	words, score := make([]string, 14), make([]int, 26)
	for i := range words {
		words[i] = strings.Repeat("a", 7)
	}
	score[0] = 10
	letters := []byte(strings.Repeat("a", 100))
	equal(t, within(t, 50, func() int { return maxScoreWords(words, letters, score) }), 980)
	equal(t, maxScoreWords(words, letters[:6], score), 0)
}
