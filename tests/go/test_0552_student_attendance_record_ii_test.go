package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, checkRecord(2), 8)
	equal(t, checkRecord(1), 3)
	equal(t, checkRecord(10101), 183236316)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 10; n++ {
		want := 0
		record := make([]byte, n)
		var fill func(i int)
		fill = func(i int) {
			if i == n {
				if strings.Count(string(record), "A") < 2 && !strings.Contains(string(record), "LLL") {
					want++
				}
				return
			}
			for _, c := range []byte("ALP") {
				record[i] = c
				fill(i + 1)
			}
		}
		fill(0)
		equal(t, checkRecord(n), want, n)
	}
}

func TestLarge(t *testing.T) {
	// Splitting at the single absence turns the count into a convolution of absence-free records.
	const n, mod = 100000, 1_000_000_007
	free := make([]int, n+1)
	free[0], free[1], free[2] = 1, 2, 4
	for i := 3; i <= n; i++ {
		free[i] = (free[i-1] + free[i-2] + free[i-3]) % mod
	}
	want := free[n]
	for i := range n {
		want = (want + free[i]*free[n-1-i]) % mod
	}
	equal(t, within(t, 50, func() int { return checkRecord(n) }), want)
}
