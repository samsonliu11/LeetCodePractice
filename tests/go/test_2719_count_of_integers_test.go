package solution

import (
	"math/big"
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, count("1", "12", 1, 8), 11)
	equal(t, count("1", "5", 1, 5), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1000 {
		a, b := r.between(1, 3000), r.between(1, 3000)
		a, b = min(a, b), max(a, b)
		low := r.between(1, 30)
		high, want := r.between(low, r.pick(30, 400)), 0
		for x := a; x <= b; x++ {
			sum := 0
			for rest := x; rest > 0; rest /= 10 {
				sum += rest % 10
			}
			if low <= sum && sum <= high {
				want++
			}
		}
		equal(t, count(strconv.Itoa(a), strconv.Itoa(b), low, high), want, a, b, low, high)
	}
}

func TestLarge(t *testing.T) {
	top := "1" + strings.Repeat("0", 22)
	equal(t, within(t, 10, func() int { return count("1", top, 1, 400) }), modulus(22))
	equal(t, count(top, top, 1, 1), 1)
	equal(t, count(top, top, 2, 400), 0)
	nines := strings.Repeat("9", 22)
	equal(t, count("1", nines, 198, 400), 1)
	// Complementing every digit mirrors the sums around 99.
	equal(t, count("1", nines, 1, 98), count("1", nines, 100, 197))
	// Sums 1 to 400 split at every point.
	for split := 1; split < 200; split += 13 {
		equal(t, (count("1", top, 1, split)+count("1", top, split+1, 400))%1000000007, modulus(22), split)
	}
}

// modulus returns 10^exponent modulo 10^9+7.
func modulus(exponent int64) int {
	return int(new(big.Int).Exp(big.NewInt(10), big.NewInt(exponent), big.NewInt(1000000007)).Int64())
}
