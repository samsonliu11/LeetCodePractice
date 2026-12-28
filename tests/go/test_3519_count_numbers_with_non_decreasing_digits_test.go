package solution

import (
	"math/big"
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countNumbers("23", "28", 8), 3)
	equal(t, countNumbers("2", "7", 2), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		limit := r.pick(20, 700, 5000)
		x, y, b, want := r.between(1, limit), r.between(1, limit), r.between(2, 10), 0
		x, y = min(x, y), max(x, y)
		for n := x; n <= y; n++ {
			rising := true
			for rest := n; rest > 0; rest /= b {
				rising = rising && rest/b%b <= rest%b
			}
			if rising {
				want++
			}
		}
		equal(t, countNumbers(strconv.Itoa(x), strconv.Itoa(y), b), want, x, y, b)
	}
}

func TestLarge(t *testing.T) {
	nines := strings.Repeat("9", 100)
	// Multisets of 100 decimal digits without the number 0.
	want := new(big.Int).Binomial(109, 9)
	want.Sub(want, big.NewInt(1))
	equal(t, within(t, 10, func() int { return countNumbers("1", nines, 10) }), int(want.Mod(want, big.NewInt(1000000007)).Int64()))
	// In base 2 only 1, 11, 111, ... qualify; 10^100 has 333 bits.
	equal(t, within(t, 10, func() int { return countNumbers("1", nines, 2) }), 332)
	equal(t, countNumbers(nines, nines, 10), 1)
}
