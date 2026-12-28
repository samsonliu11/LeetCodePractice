package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, appealSum("abbca"), int64(28))
	equal(t, appealSum("code"), int64(20))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		s := r.text(r.between(1, 15), "abcz")
		want := int64(0)
		for left := range s {
			seen := map[byte]bool{}
			for right := left; right < len(s); right++ {
				seen[s[right]] = true
				want += int64(len(seen))
			}
		}
		equal(t, appealSum(s), want, s)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	equal(t, within(t, 20, func() int64 { return appealSum(strings.Repeat("a", n)) }), int64(n*(n+1)/2))
	s := strings.Repeat("abcdefghijklmnopqrstuvwxyz", 3847)[:n]
	want := 0
	for size := 1; size <= n; size++ {
		want += min(size, 26) * (n - size + 1)
	}
	equal(t, appealSum(s), int64(want))
}
