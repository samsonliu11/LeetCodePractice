package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, canCross([]int{0, 1, 3, 5, 6, 8, 12, 17}), true)
	equal(t, canCross([]int{0, 1, 2, 3, 4, 8, 9, 11}), false)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[bool]int{}
	for round := 0; round < 3000; round++ {
		stones := []int{0}
		for range r.between(1, 10) {
			stones = append(stones, stones[len(stones)-1]+r.pick(1, 1, 2, 2, 3, 4))
		}
		last := stones[len(stones)-1]
		var hop func(at, k int) bool
		hop = func(at, k int) bool {
			if at == last {
				return true
			}
			for _, next := range []int{k - 1, k, k + 1} {
				if next > 0 && slices.Contains(stones, at+next) && hop(at+next, next) {
					return true
				}
			}
			return false
		}
		want := slices.Contains(stones, 1) && hop(1, 1)
		seen[want]++
		equal(t, canCross(stones), want, stones)
	}
	ok(t, seen[true] > 100 && seen[false] > 100, seen)
}

func TestLarge(t *testing.T) {
	stones := make([]int, 2000)
	for i := range stones {
		stones[i] = i
	}
	equal(t, within(t, 200, func() bool { return canCross(stones) }), true)
	stones[1999] = 1<<31 - 1
	equal(t, within(t, 200, func() bool { return canCross(stones) }), false)
	equal(t, canCross([]int{0, 2}), false)
}
