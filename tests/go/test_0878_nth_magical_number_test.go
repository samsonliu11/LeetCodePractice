package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, nthMagicalNumber(1, 2, 3), 2)
	equal(t, nthMagicalNumber(4, 2, 3), 6)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 300; round++ {
		a, b := r.between(2, 30), r.between(2, 30)
		count := 0
		for x := 1; count < 60; x++ {
			if x%a == 0 || x%b == 0 {
				count++
				equal(t, nthMagicalNumber(count, a, b), x, count, a, b)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	equal(t, nthMagicalNumber(1000000000, 40000, 40000), 40000*1000000000%1_000_000_007)
	// Each period of 39999 * 40000 holds 79998 magical numbers.
	equal(t, nthMagicalNumber(79998*12500, 39999, 40000), 12500*39999*40000%1_000_000_007)
}
