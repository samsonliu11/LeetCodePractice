package solution

import (
	"math/big"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxNiceDivisors(5), 6)
	equal(t, maxNiceDivisors(8), 18)
}

func TestExhaustive(t *testing.T) {
	// Largest product of positive parts with sum n, exact while it fits.
	best := []int{1}
	for n := 1; n <= 110; n++ {
		value := n
		for part := 1; part < n; part++ {
			value = max(value, part*best[n-part])
		}
		best = append(best, value)
		equal(t, maxNiceDivisors(n), value%1000000007, n)
	}
}

func TestLarge(t *testing.T) {
	// 10^9 = 3 * 333333332 + 4
	want := new(big.Int).Exp(big.NewInt(3), big.NewInt(333333332), big.NewInt(1000000007)).Int64() * 4 % 1000000007
	equal(t, int64(maxNiceDivisors(1000000000)), want)
	// Adding three factors multiplies the answer by three.
	for n := 999999000; n < 999999900; n++ {
		equal(t, maxNiceDivisors(n+3), maxNiceDivisors(n)*3%1000000007, n)
	}
}
