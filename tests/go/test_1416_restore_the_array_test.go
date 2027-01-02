package solution

import (
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numberOfArrays("1000", 10000), 1)
	equal(t, numberOfArrays("1000", 10), 0)
	equal(t, numberOfArrays("1317", 2000), 8)
	equal(t, numberOfArrays("9", 8), 0)
	equal(t, numberOfArrays("1000000000", 1000000000), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 5000 {
		n := r.between(1, 12)
		s := strconv.Itoa(r.between(1, 9)) + r.text(n-1, []string{"0123456789", "01", "012"}[r.Intn(3)])
		k := r.between(1, r.pick(9, 30, 2000, 1000000000))
		// Bit i of cuts separates digits i and i+1.
		want := 0
		for cuts := range 1 << (n - 1) {
			valid, begin := true, 0
			for i := range n {
				if i == n-1 || cuts>>i&1 == 1 {
					value, _ := strconv.Atoi(s[begin : i+1])
					valid = valid && s[begin] != '0' && value <= k
					begin = i + 1
				}
			}
			if valid {
				want++
			}
		}
		equal(t, numberOfArrays(s, k), want, s, k)
	}
}

func TestLarge(t *testing.T) {
	const n, mod = 100000, 1000000007
	// Parts of one or two ones give Fibonacci numbers.
	a, b := 1, 1
	for range n - 1 {
		a, b = b, (a+b)%mod
	}
	ones := strings.Repeat("1", n)
	equal(t, within(t, 50, func() int { return numberOfArrays(ones, 11) }), b)
	// Parts of up to ten ones sum the last ten counts.
	counts := []int{1}
	for i := 1; i <= n; i++ {
		sum := 0
		for j := max(0, i-9); j < i; j++ {
			sum += counts[j]
		}
		counts = append(counts, sum%mod)
	}
	equal(t, within(t, 50, func() int { return numberOfArrays(ones, 1000000000) }), counts[n])
	equal(t, numberOfArrays("1"+strings.Repeat("0", n-1), 1000000000), 0)
}
