package solution

import (
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, largestNumber([]int{4, 3, 2, 5, 6, 7, 2, 5, 5}, 9), "7772")
	equal(t, largestNumber([]int{7, 6, 5, 5, 5, 6, 8, 7, 8}, 12), "85")
	equal(t, largestNumber([]int{2, 4, 6, 2, 4, 6, 4, 4, 4}, 5), "0")
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		cost, target := r.ints(9, 2, r.pick(5, 9, 15)), r.between(1, 10)
		want := 0
		var paint func(left, number int)
		paint = func(left, number int) {
			if left == 0 {
				want = max(want, number)
			}
			for d, c := range cost {
				if c <= left {
					paint(left-c, number*10+d+1)
				}
			}
		}
		paint(target, 0)
		equal(t, largestNumber(cost, target), strconv.Itoa(want), cost, target)
	}
}

func TestLarge(t *testing.T) {
	cost := []int{1, 1, 1, 1, 1, 1, 1, 1, 1}
	equal(t, within(t, 20, func() string { return largestNumber(cost, 5000) }), strings.Repeat("9", 5000))
	cost[8] = 2
	equal(t, largestNumber(cost, 5000), strings.Repeat("8", 5000))
	for i := range cost {
		cost[i] = 5000
	}
	equal(t, largestNumber(cost, 4999), "0")
}
