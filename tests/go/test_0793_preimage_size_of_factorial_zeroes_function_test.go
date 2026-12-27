package solution

import (
	"sort"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, preimageSizeFZF(0), 5)
	equal(t, preimageSizeFZF(5), 0)
	equal(t, preimageSizeFZF(3), 5)
}

func TestExhaustive(t *testing.T) {
	counts, zeroes := map[int]int{}, 0
	for x := range 100000 {
		for y := x; y > 0 && y%5 == 0; y /= 5 {
			zeroes++
		}
		counts[zeroes]++
	}
	for k := range 24990 {
		equal(t, preimageSizeFZF(k), counts[k], k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for range 5000 {
		k := r.between(900000000, 1000000000)
		zeroes := func(x int) int {
			total := 0
			for x > 0 {
				x /= 5
				total += x
			}
			return total
		}
		x := sort.Search(5*k+5, func(x int) bool { return zeroes(x) >= k })
		want := 0
		if zeroes(x) == k {
			want = 5
		}
		equal(t, preimageSizeFZF(k), want, k)
	}
}
