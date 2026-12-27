package solution

import (
	"maps"
	"math/bits"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, groupStrings([]string{"a", "b", "ab", "cde"}), []int{2, 3})
	equal(t, groupStrings([]string{"a", "ab", "abc"}), []int{1, 3})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		words, sets := make([]string, r.between(1, 9)), make([]int, 9)
		for i := range words {
			letters := []byte("abcdxyz")
			r.Shuffle(len(letters), func(a, b int) { letters[a], letters[b] = letters[b], letters[a] })
			words[i] = string(letters[:r.between(1, 5)])
			for _, c := range words[i] {
				sets[i] |= 1 << (c - 'a')
			}
		}
		label := make([]int, len(words))
		for i := range label {
			label[i] = i
		}
		for range words {
			for i := range words {
				for j := range words {
					gone, added := bits.OnesCount(uint(sets[i]&^sets[j])), bits.OnesCount(uint(sets[j]&^sets[i]))
					if gone <= 1 && added <= 1 {
						label[i] = min(label[i], label[j])
						label[j] = label[i]
					}
				}
			}
		}
		counts := map[int]int{}
		for _, l := range label {
			counts[l]++
		}
		equal(t, groupStrings(words), []int{len(counts), slices.Max(slices.Collect(maps.Values(counts)))}, words)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	words := make([]string, 20000)
	for i := range words {
		p := r.Perm(26)
		word := make([]byte, 13)
		for j := range word {
			word[j] = byte('a' + p[j])
		}
		words[i] = string(word)
	}
	within(t, 500, func() []int { return groupStrings(words) })
	for i := range words {
		words[i] = "abcdefghijklmnopqrstuvwxyz"
	}
	equal(t, within(t, 500, func() []int { return groupStrings(words) }), []int{1, 20000})
}
