package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, kSum([]int{2, 4, -2}, 5), int64(2))
	equal(t, kSum([]int{1, -2, 3, 4, -10, 12}, 16), int64(10))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 500; round++ {
		top := r.pick(3, 20, 1000000000)
		nums := r.ints(r.between(1, 8), -top, top)
		sums := []int{0}
		for _, x := range nums {
			for _, s := range slices.Clone(sums) {
				sums = append(sums, s+x)
			}
		}
		slices.Sort(sums)
		for k := 1; k <= len(sums); k++ {
			equal(t, kSum(nums, k), int64(sums[len(sums)-k]), nums, k)
		}
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	equal(t, within(t, 200, func() int64 { return kSum(r.ints(n, 1000000000, 1000000000), 2000) }), int64((n-1)*1000000000))
	within(t, 200, func() int64 { return kSum(r.ints(n, -1000000000, 1000000000), 2000) })
}
