package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxSumSubmatrix([][]int{{1, 0, 1}, {0, -2, 3}}, 2), 2)
	equal(t, maxSumSubmatrix([][]int{{2, 2, -1}}, 3), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		matrix := r.grid(r.between(1, 5), r.between(1, 5), -r.pick(3, 100), 5)
		k, want := r.between(-20, 20), math.MinInt
		for a := range matrix {
			for b := a; b < len(matrix); b++ {
				for c := range matrix[0] {
					for d := c; d < len(matrix[0]); d++ {
						sum := 0
						for _, row := range matrix[a : b+1] {
							for _, x := range row[c : d+1] {
								sum += x
							}
						}
						if sum <= k {
							want = max(want, sum)
						}
					}
				}
			}
		}
		if want > math.MinInt {
			equal(t, maxSumSubmatrix(matrix, k), want, matrix, k)
		}
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 400, func() int { return maxSumSubmatrix(r.grid(100, 100, 2, 2), 99999) }), 20000)
	equal(t, within(t, 400, func() int { return maxSumSubmatrix(r.grid(100, 100, 100, 100), 250) }), 200)
}
