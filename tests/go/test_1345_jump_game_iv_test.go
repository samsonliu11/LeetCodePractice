package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minJumps([]int{100, -23, -23, 404, 100, 23, 23, 23, 3, 404}), 3)
	equal(t, minJumps([]int{7}), 0)
	equal(t, minJumps([]int{7, 6, 9, 6, 9, 6, 9, 7}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 14)
		arr := r.ints(n, -r.between(0, 4), r.between(0, 4))
		var edges [][]int
		for i := range n {
			for j := range i {
				if j == i-1 || arr[i] == arr[j] {
					edges = append(edges, []int{i, j})
				}
			}
		}
		equal(t, minJumps(arr), distances(n, edges)[0][n-1], arr)
	}
}

func TestLarge(t *testing.T) {
	n := 50000
	same, distinct := make([]int, n), make([]int, n)
	for i := range n {
		same[i], distinct[i] = 7, i-n/2
	}
	same[n-1] = 11
	equal(t, within(t, 100, func() int { return minJumps(same) }), 2)
	equal(t, within(t, 100, func() int { return minJumps(distinct) }), n-1)
}
