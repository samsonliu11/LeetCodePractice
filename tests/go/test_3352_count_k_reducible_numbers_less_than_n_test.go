package solution

import (
	"math/big"
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countKReducibleNumbers("111", 1), 3)
	equal(t, countKReducibleNumbers("1000", 2), 6)
	equal(t, countKReducibleNumbers("1", 3), 0)
}

func TestExhaustive(t *testing.T) {
	for k := 1; k <= 5; k++ {
		want := 0
		for n := 1; n <= 3000; n++ {
			equal(t, countKReducibleNumbers(strconv.FormatInt(int64(n), 2), k), want, n, k)
			x := n
			for range k {
				x = strings.Count(strconv.FormatInt(int64(x), 2), "1")
			}
			if x == 1 {
				want++
			}
		}
	}
}

func TestLarge(t *testing.T) {
	s := strings.Repeat("1", 800)
	// Five steps reduce every number of 800 bits, so all but n itself and 0 count.
	all := new(big.Int).Exp(big.NewInt(2), big.NewInt(800), big.NewInt(1000000007))
	equal(t, within(t, 20, func() int { return countKReducibleNumbers(s, 5) }), int(all.Int64())-2)
	equal(t, countKReducibleNumbers(s, 1), 800)
	equal(t, countKReducibleNumbers("1"+strings.Repeat("0", 799), 1), 799)
}
