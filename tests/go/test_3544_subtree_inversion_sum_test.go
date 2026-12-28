package solution

import (
	"math"
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, subtreeInversionSum([][]int{{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {2, 6}}, []int{4, -8, -6, 3, 7, -2, 5}, 2), int64(27))
	equal(t, subtreeInversionSum([][]int{{0, 1}, {1, 2}, {2, 3}, {3, 4}}, []int{-1, 3, -2, 4, -5}, 2), int64(9))
	equal(t, subtreeInversionSum([][]int{{0, 1}, {0, 2}}, []int{0, -1, -2}, 3), int64(3))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 700 {
		n, k := r.between(2, 9), r.between(1, 5)
		edges, nums := r.tree(n), r.ints(n, -r.pick(3, 50000), 50000)
		apart := distances(n, edges)
		// above[v] is the set of nodes on the path from the root to v.
		above := make([]int, n)
		for v := range n {
			for a := range n {
				if apart[0][a]+apart[a][v] == apart[0][v] {
					above[v] |= 1 << a
				}
			}
		}
		want := math.MinInt
		for mask := range 1 << n {
			valid, sum := true, 0
			for v := range n {
				for a := range n {
					if a != v && mask>>v&1 == 1 && (mask&above[v])>>a&1 == 1 && apart[a][v] < k {
						valid = false
					}
				}
				if bits.OnesCount(uint(mask&above[v]))%2 == 0 {
					sum += nums[v]
				} else {
					sum -= nums[v]
				}
			}
			if valid {
				want = max(want, sum)
			}
		}
		equal(t, subtreeInversionSum(edges, nums, k), int64(want), edges, nums, k)
	}
}

func TestLarge(t *testing.T) {
	n := 50000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = -50000
	}
	equal(t, within(t, 300, func() int64 { return subtreeInversionSum(line(n), nums, 50) }), int64(2500000000))
	equal(t, within(t, 300, func() int64 { return subtreeInversionSum(star(n), nums, 50) }), int64(2500000000))
	equal(t, within(t, 300, func() int64 { return subtreeInversionSum(line(n), nums, 1) }), int64(2500000000))
}
