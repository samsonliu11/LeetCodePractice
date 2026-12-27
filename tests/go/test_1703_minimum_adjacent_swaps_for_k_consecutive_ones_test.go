package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minMoves([]int{1, 0, 0, 1, 0, 1}, 2), 1)
	equal(t, minMoves([]int{1, 0, 0, 0, 0, 0, 1, 1}, 3), 5)
	equal(t, minMoves([]int{1, 1, 0, 1}, 2), 0)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 9; n++ {
		for ones := 1; ones <= n; ones++ {
			for k := 1; k <= ones; k++ {
				// Search outwards from all arrangements that contain k consecutive ones.
				steps, queue := map[int]int{}, []int{}
				for mask := range 1 << n {
					if bits.OnesCount(uint(mask)) != ones {
						continue
					}
					for i := 0; i+k <= n; i++ {
						if run := (1<<k - 1) << i; mask&run == run {
							steps[mask] = 0
							queue = append(queue, mask)
							break
						}
					}
				}
				for len(queue) > 0 {
					mask := queue[0]
					queue = queue[1:]
					for i := range n - 1 {
						if mask>>i&1 != mask>>(i+1)&1 {
							next := mask ^ 3<<i
							if _, seen := steps[next]; !seen {
								steps[next] = steps[mask] + 1
								queue = append(queue, next)
							}
						}
					}
				}
				for mask, want := range steps {
					nums := make([]int, n)
					for i := range nums {
						nums[i] = mask >> i & 1
					}
					equal(t, minMoves(nums, k), want, nums, k)
				}
			}
		}
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums := make([]int, 100000)
	for i := 0; i < len(nums); i += 2 {
		nums[i] = 1
	}
	equal(t, within(t, 50, func() int { return minMoves(nums, 50000) }), 25000*25000)
	equal(t, minMoves(r.ints(100000, 1, 1), 100000), 0)
	within(t, 50, func() int { return minMoves(append([]int{1}, r.ints(99999, 0, 1)...), 1) })
}
