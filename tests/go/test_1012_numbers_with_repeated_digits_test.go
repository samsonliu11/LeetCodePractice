package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numDupDigitsAtMostN(20), 1)
	equal(t, numDupDigitsAtMostN(100), 10)
	equal(t, numDupDigitsAtMostN(1000), 262)
}

func TestExhaustive(t *testing.T) {
	want := 0
	for n := 1; n <= 120000; n++ {
		var seen [10]bool
		for x := n; x > 0; x /= 10 {
			if seen[x%10] {
				want++
				break
			}
			seen[x%10] = true
		}
		equal(t, numDupDigitsAtMostN(n), want, n)
	}
}

func TestLarge(t *testing.T) {
	distinct, ways := 0, 9
	for size := 1; size <= 9; size++ {
		distinct += ways
		ways *= 10 - size
	}
	equal(t, numDupDigitsAtMostN(1000000000), 1000000000-distinct)
}
