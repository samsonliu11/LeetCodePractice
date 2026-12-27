package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, splitArraySameAverage([]int{1, 2, 3, 4, 5, 6, 7, 8}), true)
	equal(t, splitArraySameAverage([]int{3, 1}), false)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[bool]int{}
	for round := 0; round < 4000; round++ {
		nums, total, want := r.ints(r.between(1, 9), 0, r.pick(5, 30, 10000)), 0, false
		for _, x := range nums {
			total += x
		}
		for mask := 1; mask < 1<<len(nums)-1; mask++ {
			sum := 0
			for i, x := range nums {
				sum += x * (mask >> i & 1)
			}
			want = want || sum*len(nums) == total*bits.OnesCount(uint(mask))
		}
		seen[want]++
		equal(t, splitArraySameAverage(nums), want, nums)
	}
	ok(t, seen[true] > 300 && seen[false] > 300, seen)
}

func TestLarge(t *testing.T) {
	// Sums up to the total with the set of possible part sizes give an independent answer.
	nums := make([]int, 30)
	for i := range nums {
		nums[i] = 2 * i * i
	}
	nums[29] = 9999
	want := false
	total := 0
	for _, x := range nums {
		total += x
	}
	counts := make([]int, total+1)
	counts[0] = 1
	for _, x := range nums {
		for sum := total; sum >= x; sum-- {
			counts[sum] |= counts[sum-x] << 1
		}
	}
	for size := 1; size < 30; size++ {
		want = want || total*size%30 == 0 && counts[total*size/30]>>size&1 == 1
	}
	equal(t, within(t, 100, func() bool { return splitArraySameAverage(nums) }), want)
	equal(t, splitArraySameAverage(newRandom().ints(30, 7, 7)), true)
	equal(t, splitArraySameAverage([]int{5}), false)
}
