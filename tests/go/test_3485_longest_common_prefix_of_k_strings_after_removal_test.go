package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, longestCommonPrefix([]string{"jump", "run", "run", "jump", "run"}, 2), []int{3, 4, 4, 3, 4})
	equal(t, longestCommonPrefix([]string{"dog", "racer", "car"}, 2), []int{0, 0, 0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		words := make([]string, r.between(1, 7))
		for i := range words {
			words[i] = r.text(r.between(1, 5), "ab"[:r.between(1, 2)])
		}
		k, want := r.between(1, len(words)), make([]int, len(words))
		for i := range words {
			for _, word := range words {
				for d := range len(word) + 1 {
					shared := 0
					for j, other := range words {
						if j != i && strings.HasPrefix(other, word[:d]) {
							shared++
						}
					}
					if shared >= k {
						want[i] = max(want[i], d)
					}
				}
			}
		}
		equal(t, longestCommonPrefix(words, k), want, words, k)
	}
}

func TestLarge(t *testing.T) {
	words := make([]string, 10)
	for i := range words {
		words[i] = strings.Repeat("a", 10000)
	}
	equal(t, within(t, 300, func() []int { return longestCommonPrefix(words, 9) })[3], 10000)
	short := make([]string, 100000)
	for i := range short {
		short[i] = "z"
	}
	equal(t, within(t, 300, func() []int { return longestCommonPrefix(short, 100000) })[0], 0)
	r := newRandom()
	mixed := make([]string, 10000)
	for i := range mixed {
		mixed[i] = r.text(10, "abcdefghijklmnopqrstuvwxyz")
	}
	within(t, 300, func() []int { return longestCommonPrefix(mixed, 2) })
}
