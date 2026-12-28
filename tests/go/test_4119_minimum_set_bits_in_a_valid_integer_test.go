package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minSetBits([]int{6, 7, 3}, 2), 1)
	equal(t, minSetBits([]int{3, 5, 12}, 1), 2)
	equal(t, minSetBits([]int{2, 1}, 2), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 150 {
		nums := r.ints(r.between(1, 10), 0, r.pick(15, 127))
		k, want := r.between(1, len(nums)), -1
		if r.Intn(2) == 0 {
			k = 1
		}
		for y := 1; y < 128; y++ {
			valid := true
			for i := 0; i+k <= len(nums); i++ {
				value := 127
				for _, x := range nums[i : i+k] {
					value &= x
				}
				valid = valid && y&value != 0
			}
			if count := bits.OnesCount(uint(y)); valid && (want < 0 || count < want) {
				want = count
			}
		}
		equal(t, minSetBits(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 1 << (i % 17)
		if nums[i] > n {
			nums[i] = 1
		}
	}
	equal(t, within(t, 100, func() int { return minSetBits(nums, 1) }), 17)
	equal(t, within(t, 100, func() int { return minSetBits(nums, 2) }), -1)
	for i := range nums {
		nums[i] = 100000
	}
	equal(t, minSetBits(nums, n), 1)
}
