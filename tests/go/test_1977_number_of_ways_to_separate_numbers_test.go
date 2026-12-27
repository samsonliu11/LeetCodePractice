package solution

import (
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numberOfCombinations("327"), 2)
	equal(t, numberOfCombinations("094"), 0)
	equal(t, numberOfCombinations("0"), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		num, want := r.text(r.between(1, 11), []string{"01", "12", "0123456789"}[r.Intn(3)]), 0
		for mask := range 1 << (len(num) - 1) {
			start, last, valid := 0, 0, true
			for i := range num {
				if i == len(num)-1 || mask>>i&1 == 1 {
					value, _ := strconv.Atoi(num[start : i+1])
					valid = valid && num[start] != '0' && value >= last
					start, last = i+1, value
				}
			}
			if valid {
				want++
			}
		}
		equal(t, numberOfCombinations(num), want, num)
	}
}

func TestLarge(t *testing.T) {
	// Splits of a constant string are the partitions of its length.
	const n, mod = 3500, 1_000_000_007
	partitions := make([]int, n+1)
	partitions[0] = 1
	for part := 1; part <= n; part++ {
		for i := part; i <= n; i++ {
			partitions[i] = (partitions[i] + partitions[i-part]) % mod
		}
	}
	equal(t, within(t, 300, func() int { return numberOfCombinations(strings.Repeat("1", n)) }), partitions[n])
	equal(t, within(t, 300, func() int { return numberOfCombinations("1" + strings.Repeat("0", n-1)) }), 1)
}
