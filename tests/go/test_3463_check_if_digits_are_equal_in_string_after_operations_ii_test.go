package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, hasSameDigits("3902"), true)
	equal(t, hasSameDigits("34789"), false)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[bool]int{}
	for round := 0; round < 3000; round++ {
		s := r.text(r.between(3, r.pick(8, 150)), "0123456789"[:r.pick(2, 5, 10)])
		digits := []byte(s)
		for len(digits) > 2 {
			for i := range len(digits) - 1 {
				digits[i] = (digits[i]-'0'+digits[i+1]-'0')%10 + '0'
			}
			digits = digits[:len(digits)-1]
		}
		want := digits[0] == digits[1]
		seen[want]++
		equal(t, hasSameDigits(s), want, s)
	}
	ok(t, seen[true] > 100, seen)
}

func TestLarge(t *testing.T) {
	const n = 100000
	equal(t, within(t, 50, func() bool { return hasSameDigits(strings.Repeat("7", n)) }), true)
	equal(t, hasSameDigits(strings.Repeat("0", n-1)+"1"), false)
}
