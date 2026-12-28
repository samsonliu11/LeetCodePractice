package solution

import (
	"math/big"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, sumOfNumbers(1, 2, 2), 66)
	equal(t, sumOfNumbers(0, 1, 3), 444)
	equal(t, sumOfNumbers(5, 5, 10), 555555520)
}

func TestExhaustive(t *testing.T) {
	for l := 0; l <= 9; l++ {
		for r := l; r <= 9; r++ {
			numbers := []int{0}
			for k := 1; k <= 4; k++ {
				var next []int
				sum := 0
				for _, x := range numbers {
					for digit := l; digit <= r; digit++ {
						next = append(next, 10*x+digit)
						sum += 10*x + digit
					}
				}
				numbers = next
				equal(t, sumOfNumbers(l, r, k), sum%1000000007, l, r, k)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	const mod = 1000000007
	// Extending every number by one digit relates neighboring lengths.
	for k := 999999990; k < 1000000000; k++ {
		count := int(new(big.Int).Exp(big.NewInt(7), big.NewInt(int64(k)), big.NewInt(mod)).Int64())
		equal(t, sumOfNumbers(2, 8, k+1), (sumOfNumbers(2, 8, k)*70+35*count)%mod, k)
	}
	equal(t, sumOfNumbers(0, 0, 1000000000), 0)
}
