package solution

import (
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countDigitOne(13), 6)
	equal(t, countDigitOne(0), 0)
}

func TestExhaustive(t *testing.T) {
	want := 0
	for n := range 20000 {
		want += strings.Count(strconv.Itoa(n), "1")
		equal(t, countDigitOne(n), want, n)
	}
}

func TestLarge(t *testing.T) {
	equal(t, countDigitOne(999999999), 900000000)
	equal(t, countDigitOne(1000000000), 900000001)
}
