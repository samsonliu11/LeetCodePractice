package solution

import (
	"strings"
	"testing"
)

func contains(s, part string) bool {
	for i := range len(s) {
		if part != "" && s[i] == part[0] {
			part = part[1:]
		}
	}
	return part == ""
}

func check(t *testing.T, a, b string, size int) {
	t.Helper()
	got := shortestCommonSupersequence(a, b)
	equal(t, len(got), size, a, b, got)
	ok(t, contains(got, a) && contains(got, b), a, b, got)
}

func TestExamples(t *testing.T) {
	check(t, "abac", "cab", 5)
	check(t, "aaaaaaaa", "aaaaaaaa", 8)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1000 {
		a, b := r.text(r.between(1, 10), "abc"), r.text(r.between(1, 10), "abc")
		longest := 0
		for mask := range 1 << len(a) {
			var part []byte
			for i := range len(a) {
				if mask>>i&1 == 1 {
					part = append(part, a[i])
				}
			}
			if len(part) > longest && contains(b, string(part)) {
				longest = len(part)
			}
		}
		check(t, a, b, len(a)+len(b)-longest)
	}
}

func TestLarge(t *testing.T) {
	a, b := strings.Repeat("a", 1000), strings.Repeat("b", 1000)
	within(t, 50, func() int { check(t, a, b, 2000); return 0 })
	check(t, a, a, 1000)
	check(t, strings.Repeat("ab", 500), strings.Repeat("ba", 500), 1001)
}
