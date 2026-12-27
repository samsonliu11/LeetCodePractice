package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numSubmatrixSumTarget([][]int{{0, 1, 0}, {1, 1, 1}, {0, 1, 0}}, 0), 4)
	equal(t, numSubmatrixSumTarget([][]int{{1, -1}, {-1, 1}}, 0), 5)
	equal(t, numSubmatrixSumTarget([][]int{{904}}, 0), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		matrix, target, want := r.grid(r.between(1, 5), r.between(1, 5), -r.pick(1, 3), 2), r.between(-4, 4), 0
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
						if sum == target {
							want++
						}
					}
				}
			}
		}
		equal(t, numSubmatrixSumTarget(matrix, target), want, matrix, target)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 400, func() int { return numSubmatrixSumTarget(r.grid(100, 100, 0, 0), 0) }), 5050*5050)
	within(t, 400, func() int { return numSubmatrixSumTarget(r.grid(100, 100, -1000, 1000), 0) })
}
