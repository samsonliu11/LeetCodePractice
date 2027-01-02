package solution

import (
	"maps"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	list := []string{"hot", "dot", "dog", "lot", "log", "cog"}
	equal(t, ladderLength("hit", "cog", list), 5)
	equal(t, ladderLength("hit", "cog", list[:5]), 0)
	equal(t, ladderLength("a", "c", []string{"a", "b", "c"}), 2)
	equal(t, ladderLength("ab", "ba", []string{"ba"}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	reached, long := 0, 0
	for range 10000 {
		size := r.between(1, 5)
		alphabet := []string{"ab", "abc", "ayz"}[r.Intn(3)]
		begin, end := r.text(size, alphabet), r.text(size, alphabet)
		if begin == end {
			continue
		}
		set := map[string]bool{}
		for range r.between(1, 30) {
			set[r.text(size, alphabet)] = true
		}
		list := slices.Sorted(maps.Keys(set))
		r.Shuffle(len(list), func(i, j int) { list[i], list[j] = list[j], list[i] })
		// Shortest distances between all words, with the begin word appended.
		words := append(slices.Clone(list), begin)
		var edges [][]int
		for a := range words {
			for b := range a {
				changes := 0
				for i := range size {
					if words[a][i] != words[b][i] {
						changes++
					}
				}
				if changes == 1 {
					edges = append(edges, []int{a, b})
				}
			}
		}
		want := 0
		if finish := slices.Index(list, end); finish >= 0 {
			if steps := distances(len(words), edges)[len(list)][finish]; steps < len(words) {
				want = steps + 1
				reached++
				if want > 5 {
					long++
				}
			}
		}
		equal(t, ladderLength(begin, end, list), want, begin, end, list)
	}
	ok(t, reached > 500 && long > 20, reached, long)
}

func TestLarge(t *testing.T) {
	// All words over two letters, far apart, and unrelated words of full length.
	spell := func(code, size, base int) string {
		word := make([]byte, size)
		for i := range word {
			word[i] = byte('a' + code%base)
			code /= base
		}
		return string(word)
	}
	var cube []string
	for code := range 1024 {
		cube = append(cube, spell(code, 10, 2))
	}
	equal(t, ladderLength("aaaaaaaaaa", "bbbbbbbbbb", cube), 11)
	var dense []string
	for code := 1; code <= 5000; code++ {
		dense = append(dense, spell(code, 10, 9))
	}
	got := within(t, 250, func() int { return ladderLength("aaaaaaaaaa", dense[4999], dense) })
	changes := 0
	for i := range 10 {
		if dense[4999][i] != 'a' {
			changes++
		}
	}
	equal(t, got, changes+1)
	equal(t, within(t, 250, func() int { return ladderLength("zzzzzzzzzz", dense[4999], dense) }), 0)
}
