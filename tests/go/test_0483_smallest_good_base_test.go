package solution

import (
	"strconv"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, smallestGoodBase("13"), "3")
	equal(t, smallestGoodBase("4681"), "8")
	equal(t, smallestGoodBase("1000000000000000000"), "999999999999999999")
}

func ones(value, base int) bool {
	for value > 0 && value%base == 1 {
		value /= base
	}
	return value == 0
}

func TestExhaustive(t *testing.T) {
	for n := 3; n <= 20000; n++ {
		k := 2
		for !ones(n, k) {
			k++
		}
		equal(t, smallestGoodBase(strconv.Itoa(n)), strconv.Itoa(k), n)
	}
}

func TestRepunits(t *testing.T) {
	// Build numbers from their base, up to the limit of 10^18.
	check := func(base, m int) {
		value := 1
		for range m {
			if value > (1000000000000000000-1)/base {
				return
			}
			value = value*base + 1
		}
		got, _ := strconv.Atoi(smallestGoodBase(strconv.Itoa(value)))
		ok(t, got <= base && ones(value, got), value, base, got)
		// Only 31 and 8191 are repunits with at least three digits in two bases.
		if value == 31 || value == 8191 {
			base = 2
		}
		equal(t, got, base, value)
	}
	for m := 2; m < 60; m++ {
		for base := 2; base < 200; base++ {
			check(base, m)
		}
	}
	r := newRandom()
	for range 20000 {
		check(r.between(2, 999999999), 2)
		check(r.between(2, 999999), 3)
		check(r.between(2, 31000), 4)
	}
	equal(t, smallestGoodBase("999999999999999999"), "999999999999999998")
}
