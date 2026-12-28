package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumMoves([]int{1, 1, 0, 0, 0, 1, 1, 0, 0, 1}, 3, 1), int64(3))
	equal(t, minimumMoves([]int{0, 0, 0, 0}, 2, 3), int64(4))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	type state struct{ bits, changes, picked int }
	for range 400 {
		n := r.between(2, 6)
		nums, changes, ones := r.ints(n, 0, 1), r.between(0, 3), 0
		bits := 0
		for i, x := range nums {
			ones += x
			bits |= x << i
		}
		if ones+changes == 0 {
			continue
		}
		k, want := r.between(1, ones+changes), math.MaxInt
		// Search all move sequences from every start.
		for alice := range n {
			start := state{bits &^ (1 << alice), changes, bits >> alice & 1}
			seen, queue := map[state]int{start: 0}, []state{start}
			for head := 0; head < len(queue); head++ {
				at := queue[head]
				if at.picked == k {
					want = min(want, seen[at])
					break
				}
				visit := func(next state) {
					if next.bits>>alice&1 == 1 {
						next.bits &^= 1 << alice
						next.picked++
					}
					if _, found := seen[next]; !found {
						seen[next] = seen[at] + 1
						queue = append(queue, next)
					}
				}
				for i := range n {
					if i != alice && at.bits>>i&1 == 0 && at.changes > 0 {
						visit(state{at.bits | 1<<i, at.changes - 1, at.picked})
					}
					for _, j := range []int{i - 1, i + 1} {
						if j >= 0 && j < n && at.bits>>i&1 == 1 && at.bits>>j&1 == 0 {
							visit(state{at.bits ^ 1<<i ^ 1<<j, at.changes, at.picked})
						}
					}
				}
			}
		}
		equal(t, minimumMoves(nums, k, changes), int64(want), nums, k, changes)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	equal(t, minimumMoves(nums, n, n), int64(2*n))
	for i := range nums {
		nums[i] = 1
	}
	// Distances to the middle: 1+1+2+2+...
	equal(t, within(t, 10, func() int64 { return minimumMoves(nums, n, 0) }), int64(n/2*n/2))
	equal(t, minimumMoves(nums, n, n), int64(2+2*(n-3)))
	equal(t, minimumMoves(nums, 1, 0), int64(0))
}
