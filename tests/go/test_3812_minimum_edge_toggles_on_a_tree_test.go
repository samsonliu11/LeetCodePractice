package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumFlips(3, [][]int{{0, 1}, {1, 2}}, "010", "100"), []int{0})
	equal(t, minimumFlips(7, [][]int{{0, 1}, {1, 2}, {2, 3}, {3, 4}, {3, 5}, {1, 6}}, "0011000", "0010001"), []int{1, 2, 5})
	equal(t, minimumFlips(2, [][]int{{0, 1}}, "00", "01"), []int{-1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(2, 9)
		edges, start, target := r.tree(n), r.text(n, "01"), r.text(n, "01")
		want := []int{-1}
		for mask := range 1 << (n - 1) {
			colors := []byte(start)
			picked := []int{}
			for i, edge := range edges {
				if mask>>i&1 == 1 {
					colors[edge[0]] ^= 1
					colors[edge[1]] ^= 1
					picked = append(picked, i)
				}
			}
			if string(colors) == target {
				want = picked
			}
		}
		equal(t, minimumFlips(n, edges, start, target), want, edges, start, target)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	start, target := strings.Repeat("0", n), "1"+strings.Repeat("0", n-2)+"1"
	equal(t, len(within(t, 100, func() []int { return minimumFlips(n, line(n), start, target) })), n-1)
	equal(t, within(t, 100, func() []int { return minimumFlips(n, star(n), start, start) }), []int{})
	equal(t, minimumFlips(n, line(n), start, "1"+start[1:]), []int{-1})
}
