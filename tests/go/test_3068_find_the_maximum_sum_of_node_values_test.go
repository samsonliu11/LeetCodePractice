package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maximumValueSum([]int{1, 2, 1}, 3, [][]int{{0, 1}, {0, 2}}), int64(6))
	equal(t, maximumValueSum([]int{2, 3}, 7, [][]int{{0, 1}}), int64(9))
	equal(t, maximumValueSum([]int{7, 7, 7, 7, 7, 7}, 3, [][]int{{0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}}), int64(42))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n, top := r.between(2, 7), r.pick(3, 15, 1000000000)
		nums, edges, k := r.ints(n, 0, top), r.tree(n), r.between(1, top)
		want := 0
		for mask := range 1 << len(edges) {
			flipped, sum := make([]int, n), 0
			for i, e := range edges {
				flipped[e[0]] ^= mask >> i & 1
				flipped[e[1]] ^= mask >> i & 1
			}
			for v, x := range nums {
				sum += x ^ k*flipped[v]
			}
			want = max(want, sum)
		}
		equal(t, maximumValueSum(nums, k, edges), int64(want), nums, k, edges)
	}
}

func TestLarge(t *testing.T) {
	const n = 20000
	nums := make([]int, n)
	equal(t, within(t, 20, func() int64 { return maximumValueSum(nums, 1000000000, line(n)) }), int64(n*1000000000))
}
