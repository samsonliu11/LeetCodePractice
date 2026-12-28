package solution

import (
	"strconv"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, kMirror(2, 5), int64(25))
	equal(t, kMirror(3, 7), int64(499))
	equal(t, kMirror(7, 17), int64(20379000))
}

func palindrome(x, base int) bool {
	text := strconv.FormatInt(int64(x), base)
	for i := range text {
		if text[i] != text[len(text)-1-i] {
			return false
		}
	}
	return true
}

func TestExhaustive(t *testing.T) {
	for k := 2; k <= 9; k++ {
		sum, n := 0, 0
		for x := 1; x < 200000 && n < 30; x++ {
			if palindrome(x, 10) && palindrome(x, k) {
				sum += x
				n++
				equal(t, kMirror(k, n), int64(sum), k, n)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	for k := 2; k <= 9; k++ {
		last := 0
		for n := 25; n <= 30; n++ {
			x := int(kMirror(k, n) - kMirror(k, n-1))
			ok(t, x > last && palindrome(x, 10) && palindrome(x, k), k, n, x)
			last = x
		}
		within(t, 200, func() int64 { return kMirror(k, 30) })
	}
}
