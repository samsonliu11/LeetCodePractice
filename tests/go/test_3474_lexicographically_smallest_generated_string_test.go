package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, generateString("TFTF", "ab"), "ababa")
	equal(t, generateString("TFTF", "abc"), "")
	equal(t, generateString("F", "d"), "a")
	equal(t, generateString("F", "a"), "b")
	equal(t, generateString("FF", "a"), "bb")
	equal(t, generateString("T", "zz"), "zz")
}

func TestExhaustive(t *testing.T) {
	// Every pattern over three letters and every sign string, against all words over four.
	checked := 0
	for m := 1; m <= 4; m++ {
		for code := range power(3, m) {
			str2 := spell(code, m, 3)
			for n := 1; n+m-1 <= 6; n++ {
				// Words are visited in increasing order, so the first per sign string is smallest.
				smallest := map[string]string{}
				for c := range power(4, n+m-1) {
					word, signs := spell(c, n+m-1, 4), make([]byte, n)
					for i := range signs {
						signs[i] = 'F'
						if word[i:i+m] == str2 {
							signs[i] = 'T'
						}
					}
					if _, found := smallest[string(signs)]; !found {
						smallest[string(signs)] = word
					}
				}
				for set := range 1 << n {
					signs := make([]byte, n)
					for i := range signs {
						signs[i] = "FT"[set>>i&1]
					}
					equal(t, generateString(string(signs), str2), smallest[string(signs)], string(signs), str2)
					checked++
				}
			}
		}
	}
	ok(t, checked > 2000, checked)
}

func power(base, exponent int) int {
	result := 1
	for range exponent {
		result *= base
	}
	return result
}

// spell writes code in the given base, most significant letter first.
func spell(code, size, base int) string {
	word := make([]byte, size)
	for i := size - 1; i >= 0; i-- {
		word[i] = byte('a' + code%base)
		code /= base
	}
	return string(word)
}

func TestLarge(t *testing.T) {
	const n, m = 10000, 500
	a := strings.Repeat("a", m)
	got := within(t, 50, func() string { return generateString(strings.Repeat("F", n), a) })
	// The first window breaks at its end, and each next break is a full window later.
	equal(t, got, strings.Repeat(a[1:]+"b", (n+m-1)/m)+a[:(n+m-1)%m])
	equal(t, within(t, 50, func() string { return generateString(strings.Repeat("T", n), a) }), strings.Repeat("a", n+m-1))
	equal(t, within(t, 50, func() string { return generateString(strings.Repeat("T", n), a[1:]+"b") }), "")
	equal(t, within(t, 50, func() string { return generateString(strings.Repeat("T", n-1)+"F", a) }), strings.Repeat("a", n+m-2)+"b")
	// The last open position belongs to a window that is otherwise fixed, so it must break too.
	equal(t, within(t, 50, func() string { return generateString("T"+strings.Repeat("F", n-2)+"T", a) }),
		a+"b"+strings.Repeat(a[1:]+"b", (n-m-2)/m)+strings.Repeat("a", (n-m-2)%m-1)+"b"+a)
}
