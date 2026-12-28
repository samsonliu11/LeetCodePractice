package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, kthSmallest([][]int{{1, 3, 11}, {2, 4, 6}}, 5), 7)
	equal(t, kthSmallest([][]int{{1, 3, 11}, {2, 4, 6}}, 9), 17)
	equal(t, kthSmallest([][]int{{1, 10, 10}, {1, 4, 5}, {2, 3, 6}}, 7), 9)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		m, n := r.between(1, 4), r.between(1, 5)
		mat := make([][]int, m)
		all := []int{0}
		for i := range mat {
			mat[i] = sorted(r.ints(n, 1, r.pick(3, 20, 5000)))
			var next []int
			for _, sum := range all {
				for _, x := range mat[i] {
					next = append(next, sum+x)
				}
			}
			all = next
		}
		k := r.between(1, min(200, len(all)))
		equal(t, kthSmallest(mat, k), sorted(all)[k-1], mat, k)
	}
}

func TestLarge(t *testing.T) {
	mat := make([][]int, 40)
	for i := range mat {
		mat[i] = make([]int, 40)
		for j := range mat[i] {
			mat[i][j] = 1 + j*128
		}
	}
	// One sum of 40, then 40 single steps, then 40 + 780 double steps.
	equal(t, within(t, 100, func() int { return kthSmallest(mat, 1) }), 40)
	equal(t, kthSmallest(mat, 41), 168)
	equal(t, within(t, 100, func() int { return kthSmallest(mat, 200) }), 296)
	equal(t, kthSmallest([][]int{{5000}}, 1), 5000)
}
