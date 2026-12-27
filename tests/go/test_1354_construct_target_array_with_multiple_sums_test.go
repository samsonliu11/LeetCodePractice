package solution

import (
	"fmt"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, isPossible([]int{9, 3, 5}), true)
	equal(t, isPossible([]int{1, 1, 1, 2}), false)
	equal(t, isPossible([]int{8, 5}), true)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 4; n++ {
		const top = 14
		reachable := map[string]bool{}
		var expand func(a []int)
		expand = func(a []int) {
			key := fmt.Sprint(a)
			if reachable[key] {
				return
			}
			reachable[key] = true
			sum := 0
			for _, x := range a {
				sum += x
			}
			for i := range a {
				if sum <= top && sum != a[i] {
					next := slices.Clone(a)
					next[i] = sum
					expand(next)
				}
			}
		}
		expand(newRandom().ints(n, 1, 1))
		target := make([]int, n)
		var visit func(i int)
		visit = func(i int) {
			if i == n {
				equal(t, isPossible(target), reachable[fmt.Sprint(target)], target)
				return
			}
			for target[i] = 1; target[i] <= top; target[i]++ {
				visit(i + 1)
			}
		}
		visit(0)
	}
}

func TestLarge(t *testing.T) {
	ones := newRandom().ints(50000, 1, 1)
	equal(t, within(t, 100, func() bool { return isPossible(ones) }), true)
	ones[7] = 50000
	equal(t, isPossible(ones), true)
	ones[7] = 1000000000
	equal(t, isPossible(ones), 1000000000%49999 == 1)
	equal(t, isPossible([]int{1, 1000000000}), true)
	equal(t, isPossible([]int{1000000000}), false)
}
