package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, longestValidParentheses("(()"), 2)
	equal(t, longestValidParentheses(")()())"), 4)
	equal(t, longestValidParentheses(""), 0)
}

func TestExhaustive(t *testing.T) {
	for n := range 13 {
		for mask := range 1 << n {
			s := make([]byte, n)
			for i := range s {
				s[i] = "()"[mask>>i&1]
			}
			want := 0
			for left := range s {
				depth := 0
				for right := left; right < n && depth >= 0; right++ {
					if s[right] == '(' {
						depth++
					} else {
						depth--
					}
					if depth == 0 {
						want = max(want, right-left+1)
					}
				}
			}
			equal(t, longestValidParentheses(string(s)), want, string(s))
		}
	}
}

func TestLarge(t *testing.T) {
	deep := strings.Repeat("(", 15000) + strings.Repeat(")", 15000)
	equal(t, within(t, 20, func() int { return longestValidParentheses(deep) }), 30000)
	equal(t, longestValidParentheses(deep[:29999]), 29998)
	equal(t, longestValidParentheses(deep[:15000]), 0)
}
