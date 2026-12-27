package solution

import (
	"strconv"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, superpalindromesInRange("4", "1000"), 4)
	equal(t, superpalindromesInRange("1", "2"), 1)
}

func TestExhaustive(t *testing.T) {
	mirrored := func(x int) bool {
		s := strconv.Itoa(x)
		for i := range len(s) / 2 {
			if s[i] != s[len(s)-1-i] {
				return false
			}
		}
		return true
	}
	var all []int
	for root := 1; root < 1000000; root++ {
		if mirrored(root) && mirrored(root*root) {
			all = append(all, root*root)
		}
	}
	r := newRandom()
	for round := 0; round < 60; round++ {
		a, b := r.pick(all...)+r.between(-1, 1), r.pick(all...)+r.between(-1, 1)
		a, b = max(1, min(a, b)), max(a, b)
		want := 0
		for _, x := range all {
			if a <= x && x <= b {
				want++
			}
		}
		equal(t, superpalindromesInRange(strconv.Itoa(a), strconv.Itoa(b)), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 100, func() int { return superpalindromesInRange("1", "999999999999999999") }), 70)
}
