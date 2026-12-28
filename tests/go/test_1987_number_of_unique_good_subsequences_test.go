package solution

import (
	"fmt"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numberOfUniqueGoodSubsequences("001"), 2)
	equal(t, numberOfUniqueGoodSubsequences("11"), 2)
	equal(t, numberOfUniqueGoodSubsequences("101"), 5)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 10; n++ {
		for code := range 1 << n {
			binary := fmt.Sprintf("%0*b", n, code)
			seen := map[string]bool{}
			for mask := 1; mask < 1<<n; mask++ {
				var part []byte
				for i := range n {
					if mask>>i&1 == 1 {
						part = append(part, binary[i])
					}
				}
				if part[0] == '1' || len(part) == 1 {
					seen[string(part)] = true
				}
			}
			equal(t, numberOfUniqueGoodSubsequences(binary), len(seen), binary)
		}
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	equal(t, numberOfUniqueGoodSubsequences(strings.Repeat("0", n)), 1)
	equal(t, within(t, 20, func() int { return numberOfUniqueGoodSubsequences(strings.Repeat("1", n)) }), n)
	// Alternating digits add up like Fibonacci numbers.
	a, b := 0, 1
	for range n {
		a, b = b, (a+b)%1000000007
	}
	equal(t, numberOfUniqueGoodSubsequences(strings.Repeat("10", n/2)), (a+b)%1000000007)
}
