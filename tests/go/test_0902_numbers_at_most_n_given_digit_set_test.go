package solution

import (
	"slices"
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, atMostNGivenDigitSet([]string{"1", "3", "5", "7"}, 100), 20)
	equal(t, atMostNGivenDigitSet([]string{"1", "4", "9"}, 1000000000), 29523)
	equal(t, atMostNGivenDigitSet([]string{"7"}, 8), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 300 {
		mask, n := r.between(1, 511), r.between(1, r.pick(9, 120, 4000))
		var digits []string
		for i := range 9 {
			if mask>>i&1 == 1 {
				digits = append(digits, strconv.Itoa(i+1))
			}
		}
		want := 0
		for x := 1; x <= n; x++ {
			if strings.Trim(strconv.Itoa(x), strings.Join(digits, "")) == "" {
				valid := true
				for _, c := range strconv.Itoa(x) {
					valid = valid && slices.Contains(digits, string(c))
				}
				if valid {
					want++
				}
			}
		}
		equal(t, atMostNGivenDigitSet(digits, n), want, digits, n)
	}
}

func TestLarge(t *testing.T) {
	all := strings.Split("123456789", "")
	// 9 + 9^2 + ... + 9^9; the ten-digit bound itself contains zeros.
	equal(t, atMostNGivenDigitSet(all, 1000000000), 435848049)
	equal(t, atMostNGivenDigitSet(all, 999999999), 435848049)
	equal(t, atMostNGivenDigitSet([]string{"9"}, 999999998), 8)
}
