package solution

import (
	"fmt"
	"math/big"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countBalancedPermutations("123"), 2)
	equal(t, countBalancedPermutations("112"), 1)
	equal(t, countBalancedPermutations("12345"), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 400 {
		num := r.text(r.between(2, 7), []string{"0123456789", "012", "09"}[r.Intn(3)])
		seen, want := map[string]bool{}, 0
		digits := make([]int, len(num))
		for i := range num {
			digits[i] = int(num[i] - '0')
		}
		permute(digits, func(row []int) {
			if text := fmt.Sprint(row); !seen[text] {
				seen[text] = true
				balance := 0
				for i, c := range row {
					balance += (1 - 2*(i%2)) * c
				}
				if balance == 0 {
					want++
				}
			}
		})
		equal(t, countBalancedPermutations(num), want, num)
	}
}

func TestLarge(t *testing.T) {
	equal(t, countBalancedPermutations(strings.Repeat("9", 80)), 1)
	// Forty nines and forty zeros: twenty nines on each side.
	side := new(big.Int).Binomial(40, 20)
	want := side.Mul(side, side)
	num := strings.Repeat("90", 40)
	equal(t, within(t, 30, func() int { return countBalancedPermutations(num) }), int(want.Mod(want, big.NewInt(1000000007)).Int64()))
	within(t, 30, func() int { return countBalancedPermutations(strings.Repeat("0123456789", 8)) })
	equal(t, countBalancedPermutations("90"), 0)
}
