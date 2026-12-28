package solution

import (
	"fmt"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, findTheString([][]int{{4, 0, 2, 0}, {0, 3, 0, 1}, {2, 0, 2, 0}, {0, 1, 0, 1}}), "abab")
	equal(t, findTheString([][]int{{4, 3, 2, 1}, {3, 3, 2, 1}, {2, 2, 2, 1}, {1, 1, 1, 1}}), "aaaa")
	equal(t, findTheString([][]int{{4, 3, 2, 1}, {3, 3, 2, 1}, {2, 2, 2, 1}, {1, 1, 1, 3}}), "")
}

func matrix(word string) [][]int {
	result := make([][]int, len(word))
	for i := range result {
		result[i] = make([]int, len(word))
		for j := range result[i] {
			for k := 0; max(i, j)+k < len(word) && word[i+k] == word[j+k]; k++ {
				result[i][j]++
			}
		}
	}
	return result
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(1, 5)
		lcp := matrix(r.text(n, "abcd"))
		if r.Intn(3) == 0 {
			lcp[r.Intn(n)][r.Intn(n)] = r.between(0, n)
		}
		// Enumerate words in alphabetical order.
		want, count := "", 1
		for range n {
			count *= n
		}
		for code := 0; code < count && want == ""; code++ {
			word := make([]byte, n)
			for i, rest := n-1, code; i >= 0; i, rest = i-1, rest/n {
				word[i] = 'a' + byte(rest%n)
			}
			if fmt.Sprint(matrix(string(word))) == fmt.Sprint(lcp) {
				want = string(word)
			}
		}
		equal(t, findTheString(lcp), want, lcp)
	}
}

func TestLarge(t *testing.T) {
	word := strings.Repeat("a", 1000)
	lcp := matrix(word)
	equal(t, within(t, 50, func() string { return findTheString(lcp) }), word)
	lcp[0][999] = 0
	equal(t, findTheString(lcp), "")
	alphabet := "abcdefghijklmnopqrstuvwxyz"
	equal(t, findTheString(matrix(alphabet)), alphabet)
	equal(t, findTheString(matrix(alphabet+"A")), "")
}
