package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumCost("abcd", "acbe", []string{"a", "b", "c", "c", "e", "d"}, []string{"b", "c", "b", "e", "b", "e"}, []int{2, 5, 5, 1, 2, 20}), int64(28))
	equal(t, minimumCost("abcdefgh", "acdeeghh", []string{"bcd", "fgh", "thh"}, []string{"cde", "thh", "ghh"}, []int{1, 3, 5}), int64(9))
	equal(t, minimumCost("abcdefgh", "addddddd", []string{"bcd", "defgh"}, []string{"ddd", "ddddd"}, []int{100, 1578}), int64(-1))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(1, 5)
		source, target := r.text(n, "abc"), r.text(n, "abc")
		var original, changed []string
		var cost []int
		for range r.between(1, 9) {
			size := r.between(1, min(n, 3))
			a, b := r.text(size, "abc"), r.text(size, "abc")
			if a != b {
				original, changed, cost = append(original, a), append(changed, b), append(cost, r.between(1, 20))
			}
		}
		if len(cost) == 0 {
			continue
		}
		// Cheapest chain between two equally long strings, by repeated relaxation.
		chain := func(a, b string) int {
			reach := map[string]int{a: 0}
			for changedAny := true; changedAny; {
				changedAny = false
				for i := range cost {
					if c, found := reach[original[i]]; found {
						if old, known := reach[changed[i]]; !known || c+cost[i] < old {
							reach[changed[i]], changedAny = c+cost[i], true
						}
					}
				}
			}
			if c, found := reach[b]; found {
				return c
			}
			return 1 << 40
		}
		want := 1 << 40
		for mask := range 1 << (n - 1) {
			first, sum := 0, 0
			for i := range n {
				if i == n-1 || mask>>i&1 == 1 {
					sum += chain(source[first:i+1], target[first:i+1])
					first = i + 1
				}
			}
			want = min(want, sum)
		}
		if want >= 1<<40 {
			want = -1
		}
		equal(t, minimumCost(source, target, original, changed, cost), int64(want), source, target, original, changed, cost)
	}
}

func TestLarge(t *testing.T) {
	n := 1000
	source, target := strings.Repeat("a", n), strings.Repeat("b", n)
	original, changed, cost := make([]string, 100), make([]string, 100), make([]int, 100)
	for i := range cost {
		size := n - i
		if i == 99 {
			size = 1
		}
		original[i], changed[i], cost[i] = source[:size], target[:size], 1000000
	}
	equal(t, within(t, 400, func() int64 { return minimumCost(source, target, original, changed, cost) }), int64(1000000))
	equal(t, minimumCost(source, target, original[99:], changed[99:], cost[99:]), int64(1000000000))
}
