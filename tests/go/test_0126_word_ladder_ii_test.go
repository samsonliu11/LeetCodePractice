package solution

import (
	"maps"
	"slices"
	"strings"
	"testing"
)

func flat(ladders [][]string) []string {
	var lines []string
	for _, ladder := range ladders {
		lines = append(lines, strings.Join(ladder, " "))
	}
	slices.Sort(lines)
	return lines
}

func TestExamples(t *testing.T) {
	list := []string{"hot", "dot", "dog", "lot", "log", "cog"}
	equal(t, flat(findLadders("hit", "cog", list)), []string{"hit hot dot dog cog", "hit hot lot log cog"})
	equal(t, flat(findLadders("hit", "cog", list[:5])), nil)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	found := 0
	for round := 0; round < 1500; round++ {
		size := r.between(1, 3)
		begin, end := r.text(size, "abc"), r.text(size, "abc")
		if begin == end {
			continue
		}
		set := map[string]bool{}
		for range r.between(1, 14) {
			set[r.text(size, "abc")] = true
		}
		list := slices.Collect(maps.Keys(set))
		// Extend all simple sequences level by level until some reach the target.
		level, want := [][]string{{begin}}, []string(nil)
		for len(level) > 0 && want == nil {
			var next [][]string
			for _, path := range level {
				for _, word := range list {
					changes, last := 0, path[len(path)-1]
					for i := range size {
						if word[i] != last[i] {
							changes++
						}
					}
					if changes == 1 && !slices.Contains(path, word) {
						longer := append(slices.Clone(path), word)
						next = append(next, longer)
						if word == end {
							want = append(want, strings.Join(longer, " "))
						}
					}
				}
			}
			if level = next; len(level) > 20000 {
				t.Fatal("reference grew too large")
			}
		}
		slices.Sort(want)
		found += len(want)
		equal(t, flat(findLadders(begin, end, list)), want, begin, end, list)
	}
	ok(t, found > 500, found)
}

func TestLarge(t *testing.T) {
	var list []string
	for i := range 500 {
		list = append(list, string([]byte{byte('a' + i/125), byte('a' + i/25%5), byte('a' + i/5%5), byte('a' + i%5), 'a'}))
	}
	got := within(t, 200, func() [][]string { return findLadders("aaaaa", "deeea", list) })
	equal(t, len(got), 24)
}
