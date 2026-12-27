// Time: O(|s| + |p|)
// Space: O(|s| + |p|)
// Topic: Knuth-Morris-Pratt, Two Pointers, String

import (
	"math"
	"strings"
)

func shortestMatchingSubstring(s string, p string) int {
	// find lists all start positions of a pattern; an empty one occurs at every position.
	find := func(pattern string) []int {
		var starts []int
		if pattern == "" {
			for i := range len(s) + 1 {
				starts = append(starts, i)
			}
			return starts
		}
		text := pattern + "*" + s
		border := make([]int, len(text))
		for i, size := 1, 0; i < len(text); i++ {
			for size > 0 && text[i] != text[size] {
				size = border[size-1]
			}
			if text[i] == text[size] {
				size++
			}
			border[i] = size
			if size == len(pattern) {
				starts = append(starts, i-2*size)
			}
		}
		return starts
	}
	parts := strings.Split(p, "*")
	heads, tails := find(parts[0]), find(parts[2])
	best := math.MaxInt
	// Around each middle match, take the closest head before it and the closest tail after it.
	h, c := 0, 0
	for _, middle := range find(parts[1]) {
		for h < len(heads) && heads[h]+len(parts[0]) <= middle {
			h++
		}
		for c < len(tails) && tails[c] < middle+len(parts[1]) {
			c++
		}
		if h > 0 && c < len(tails) {
			best = min(best, tails[c]+len(parts[2])-heads[h-1])
		}
	}
	if best == math.MaxInt {
		return -1
	}
	return best
}
