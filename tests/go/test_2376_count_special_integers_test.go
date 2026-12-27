package solution

import (
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countSpecialNumbers(20), 19)
	equal(t, countSpecialNumbers(5), 5)
	equal(t, countSpecialNumbers(135), 110)
}

func TestExhaustive(t *testing.T) {
	want := 0
	for n := 1; n <= 120000; n++ {
		s := strconv.Itoa(n)
		special := true
		for i := range s {
			special = special && strings.IndexByte(s, s[i]) == i
		}
		if special {
			want++
		}
		equal(t, countSpecialNumbers(n), want, n)
	}
}

func TestLarge(t *testing.T) {
	below, ways := 0, 9
	for size := 1; size <= 9; size++ {
		below += ways
		ways *= 10 - size
	}
	equal(t, countSpecialNumbers(1000000000), below)
	equal(t, countSpecialNumbers(1999999999), below+362880)
	equal(t, countSpecialNumbers(2000000000), below+362880)
}
