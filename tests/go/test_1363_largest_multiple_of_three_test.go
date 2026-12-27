package solution

import (
	"slices"
	"strconv"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, largestMultipleOfThree([]int{8, 1, 9}), "981")
	equal(t, largestMultipleOfThree([]int{8, 6, 7, 1, 0}), "8760")
	equal(t, largestMultipleOfThree([]int{1}), "")
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		digits, best := r.ints(r.between(1, 9), 0, 9), -1
		if round%3 == 0 {
			for i := range digits {
				digits[i] = r.pick(0, 1, 2, 5, 8)
			}
		}
		order := slices.Clone(digits)
		slices.Sort(order)
		slices.Reverse(order)
		for mask := 1; mask < 1<<len(order); mask++ {
			value := 0
			for i, d := range order {
				if mask>>i&1 == 1 {
					value = value*10 + d
				}
			}
			if value%3 == 0 {
				best = max(best, value)
			}
		}
		want := ""
		if best >= 0 {
			want = strconv.Itoa(best)
		}
		equal(t, largestMultipleOfThree(digits), want, digits)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 20, func() string { return largestMultipleOfThree(r.ints(10000, 0, 0)) }), "0")
	equal(t, len(largestMultipleOfThree(r.ints(10000, 1, 1))), 9999)
	equal(t, len(largestMultipleOfThree(r.ints(10000, 2, 2))), 9999)
}
