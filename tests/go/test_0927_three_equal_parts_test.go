package solution

import (
	"fmt"
	"strings"
	"testing"
)

func check(t *testing.T, arr []int, possible bool) {
	t.Helper()
	got := threeEqualParts(arr)
	equal(t, len(got), 2)
	if !possible {
		equal(t, got, []int{-1, -1}, arr)
		return
	}
	i, j := got[0], got[1]
	ok(t, 0 <= i && i+1 < j && j < len(arr), arr, got)
	a, b, c := trimmed(arr[:i+1]), trimmed(arr[i+1:j]), trimmed(arr[j:])
	equal(t, b, a, got)
	equal(t, c, a, got)
}

func trimmed(bits []int) string {
	return strings.TrimLeft(strings.Trim(strings.ReplaceAll(fmt.Sprint(bits), " ", ""), "[]"), "0")
}

func TestExamples(t *testing.T) {
	check(t, []int{1, 0, 1, 0, 1}, true)
	check(t, []int{1, 1, 0, 1, 1}, false)
	check(t, []int{1, 1, 0, 0, 1}, true)
}

func TestExhaustive(t *testing.T) {
	for n := 3; n <= 11; n++ {
		for code := range 1 << n {
			arr := make([]int, n)
			for i := range arr {
				arr[i] = code >> i & 1
			}
			possible := false
			for i := range n {
				for j := i + 2; j < n && !possible; j++ {
					a := trimmed(arr[:i+1])
					possible = a == trimmed(arr[i+1:j]) && a == trimmed(arr[j:])
				}
			}
			check(t, arr, possible)
		}
	}
}

func TestLarge(t *testing.T) {
	arr := make([]int, 30000)
	check(t, arr, true)
	for i := range arr {
		arr[i] = 1
	}
	within(t, 10, func() []int { return threeEqualParts(arr) })
	check(t, arr, true)
	arr[0] = 0
	check(t, arr, false)
	arr[10000], arr[20000] = 0, 0
	check(t, arr, true)
}
