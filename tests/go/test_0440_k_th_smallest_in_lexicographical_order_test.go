package solution

import (
	"slices"
	"strconv"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, findKthNumber(13, 2), 10)
	equal(t, findKthNumber(1, 1), 1)
}

func TestExhaustive(t *testing.T) {
	for _, n := range []int{1, 9, 10, 11, 99, 100, 101, 1234} {
		names := make([]string, n)
		for i := range names {
			names[i] = strconv.Itoa(i + 1)
		}
		slices.Sort(names)
		for i, name := range names {
			equal(t, strconv.Itoa(findKthNumber(n, i+1)), name, n, i+1)
		}
	}
}

func TestLarge(t *testing.T) {
	n := 1000000000
	equal(t, findKthNumber(n, n), 999999999)
	equal(t, findKthNumber(n, 10), 1000000000)
	equal(t, findKthNumber(n, 11), 100000001)
	equal(t, findKthNumber(n-1, n-1), 999999999)
}
