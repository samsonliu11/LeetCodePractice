package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, isScramble("great", "rgeat"), true)
	equal(t, isScramble("abcde", "caebd"), false)
	equal(t, isScramble("a", "a"), true)
}

// scrambles returns every string that s can turn into.
func scrambles(s string, memo map[string]map[string]bool) map[string]bool {
	if known := memo[s]; known != nil {
		return known
	}
	all := map[string]bool{s: true}
	for i := 1; i < len(s); i++ {
		for a := range scrambles(s[:i], memo) {
			for b := range scrambles(s[i:], memo) {
				all[a+b], all[b+a] = true, true
			}
		}
	}
	memo[s] = all
	return all
}

func TestExhaustive(t *testing.T) {
	memo := map[string]map[string]bool{}
	for _, s := range []string{"abcdef", "aabbcd", "abab", "abcde", "aabbab"} {
		all := scrambles(s, memo)
		letters := []int{}
		for _, c := range s {
			letters = append(letters, int(c))
		}
		permute(letters, func(order []int) {
			var other []byte
			for _, c := range order {
				other = append(other, byte(c))
			}
			equal(t, isScramble(s, string(other)), all[string(other)], s, string(other))
		})
	}
}

func TestRandom(t *testing.T) {
	r := newRandom()
	memo := map[string]map[string]bool{}
	for range 1500 {
		n := r.between(1, 6)
		a, b := r.text(n, "ab"), r.text(n, "ab")
		equal(t, isScramble(a, b), scrambles(a, memo)[b], a, b)
	}
	// Scrambles built by the definition must be recognized at full size.
	var shuffle func(s string) string
	shuffle = func(s string) string {
		if len(s) == 1 {
			return s
		}
		i := r.between(1, len(s)-1)
		a, b := shuffle(s[:i]), shuffle(s[i:])
		if r.Intn(2) == 0 {
			a, b = b, a
		}
		return a + b
	}
	for range 300 {
		s := r.text(30, "abcdefghij")
		equal(t, isScramble(s, shuffle(s)), true, s)
	}
}

func TestLarge(t *testing.T) {
	s := "abcdefghijklmnopqrstuvwxyzabcd"
	// The pattern 2413 is the smallest one that no scramble produces.
	equal(t, isScramble("abcd", "bdac"), false)
	equal(t, within(t, 20, func() bool { return isScramble(s, s[1:]+"a") }), true)
	a := strings.Repeat("a", 29) + "b"
	equal(t, within(t, 20, func() bool { return isScramble(a, "b"+strings.Repeat("a", 29)) }), true)
	equal(t, isScramble(a, strings.Repeat("a", 30)), false)
}
