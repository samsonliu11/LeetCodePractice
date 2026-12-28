package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumIncrements([]int{1, 2, 3}, []int{4}), 1)
	equal(t, minimumIncrements([]int{8, 4}, []int{10, 5}), 2)
	equal(t, minimumIncrements([]int{7, 9, 10}, []int{7}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1200 {
		limit := r.pick(5, 12)
		target := r.ints(r.between(1, 3), 1, limit)
		nums := r.ints(r.between(len(target), 5), 1, limit)
		// Give each target to one number and raise that number step by step.
		want := math.MaxInt
		total := 1
		for range target {
			total *= len(nums)
		}
		for code := range total {
			sum := 0
			for i, x := range nums {
				for ; ; x++ {
					fits := true
					for j, rest := 0, code; j < len(target); j, rest = j+1, rest/len(nums) {
						fits = fits && (rest%len(nums) != i || x%target[j] == 0)
					}
					if fits {
						break
					}
					sum++
				}
			}
			want = min(want, sum)
		}
		equal(t, minimumIncrements(nums, target), want, nums, target)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 50000)
	for i := range nums {
		nums[i] = 10000
	}
	target := []int{9973, 9967, 9949, 9941}
	want := 0
	for _, x := range target {
		want += 2*x - 10000
	}
	equal(t, within(t, 150, func() int { return minimumIncrements(nums, target) }), want)
	equal(t, minimumIncrements([]int{1}, []int{10000}), 9999)
}
