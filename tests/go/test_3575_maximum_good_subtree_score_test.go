package solution

import (
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, goodSubtreeSum([]int{2, 3}, []int{-1, 0}), 8)
	equal(t, goodSubtreeSum([]int{1, 5, 2}, []int{-1, 0, 0}), 15)
	equal(t, goodSubtreeSum([]int{34, 1, 2}, []int{-1, 0, 1}), 42)
	equal(t, goodSubtreeSum([]int{3, 22, 5}, []int{-1, 0, 1}), 18)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 500 {
		n := r.between(1, 9)
		vals, par := r.ints(n, 1, r.pick(9, 99, 12345)), make([]int, n)
		par[0] = -1
		for v := 1; v < n; v++ {
			par[v] = r.Intn(v)
		}
		want := 0
		for root := range n {
			var members []int
			for v := range n {
				at := v
				for at > root {
					at = par[at]
				}
				if at == root {
					members = append(members, v)
				}
			}
			most := 0
			for mask := range 1 << len(members) {
				text, sum := "", 0
				for i, v := range members {
					if mask>>i&1 == 1 {
						text += strconv.Itoa(vals[v])
						sum += vals[v]
					}
				}
				good := true
				for _, digit := range "0123456789" {
					good = good && strings.Count(text, string(digit)) <= 1
				}
				if good {
					most = max(most, sum)
				}
			}
			want += most
		}
		equal(t, goodSubtreeSum(vals, par), want, vals, par)
	}
}

func TestLarge(t *testing.T) {
	n := 500
	vals, chain, wide := make([]int, n), make([]int, n), make([]int, n)
	for i := range vals {
		vals[i] = 987654321
		chain[i] = i - 1
	}
	wide[0] = -1
	want := 987654321 * n % 1000000007
	equal(t, within(t, 150, func() int { return goodSubtreeSum(vals, chain) }), want)
	equal(t, within(t, 150, func() int { return goodSubtreeSum(vals, wide) }), want)
	// Parents may have larger numbers than their children.
	equal(t, goodSubtreeSum([]int{1, 2, 3}, []int{-1, 2, 0}), 6+2+5)
}
