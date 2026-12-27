package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minKBitFlips([]int{0, 1, 0}, 1), 2)
	equal(t, minKBitFlips([]int{1, 1, 0}, 2), -1)
	equal(t, minKBitFlips([]int{0, 0, 0, 1, 0, 1, 1, 0}, 3), 3)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 9; n++ {
		for k := 1; k <= n; k++ {
			steps := make([]int, 1<<n)
			for i := range steps {
				steps[i] = -1
			}
			steps[1<<n-1] = 0
			queue := []int{1<<n - 1}
			for len(queue) > 0 {
				mask := queue[0]
				queue = queue[1:]
				for i := 0; i+k <= n; i++ {
					if next := mask ^ (1<<k-1)<<i; steps[next] < 0 {
						steps[next] = steps[mask] + 1
						queue = append(queue, next)
					}
				}
			}
			for mask, want := range steps {
				nums := make([]int, n)
				for i := range nums {
					nums[i] = mask >> i & 1
				}
				kept := slices.Clone(nums)
				equal(t, minKBitFlips(nums, k), want, nums, k)
				equal(t, nums, kept)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	zeros := r.ints(100000, 0, 0)
	equal(t, within(t, 20, func() int { return minKBitFlips(zeros, 50000) }), 2)
	equal(t, minKBitFlips(zeros, 1), 100000)
	equal(t, minKBitFlips(zeros, 99999), -1)
}
