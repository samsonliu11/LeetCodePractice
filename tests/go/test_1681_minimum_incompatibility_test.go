package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumIncompatibility([]int{1, 2, 1, 4}, 2), 4)
	equal(t, minimumIncompatibility([]int{6, 3, 8, 1, 3, 1, 2, 2}, 4), 6)
	equal(t, minimumIncompatibility([]int{5, 3, 3, 6, 3, 3}, 3), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	impossible := 0
	for round := 0; round < 1000; round++ {
		k, size := r.between(1, 4), r.between(1, 4)
		if k*size > 9 {
			continue
		}
		nums := r.ints(k*size, 1, r.between(max(1, k*size/2), k*size))
		groups, want := make([][]int, k), -1
		var assign func(i int)
		assign = func(i int) {
			if i == len(nums) {
				sum := 0
				for _, group := range groups {
					sum += slices.Max(group) - slices.Min(group)
				}
				if want < 0 || sum < want {
					want = sum
				}
				return
			}
			for g := range groups {
				if len(groups[g]) < size && !slices.Contains(groups[g], nums[i]) {
					groups[g] = append(groups[g], nums[i])
					assign(i + 1)
					groups[g] = groups[g][:len(groups[g])-1]
				}
				if len(groups[g]) == 0 {
					break
				}
			}
		}
		assign(0)
		if want < 0 {
			impossible++
		}
		equal(t, minimumIncompatibility(nums, k), want, nums, k)
	}
	ok(t, impossible > 30, impossible)
}

func TestLarge(t *testing.T) {
	nums := line16()
	equal(t, within(t, 400, func() int { return minimumIncompatibility(nums, 1) }), 15)
	equal(t, within(t, 400, func() int { return minimumIncompatibility(nums, 4) }), 12)
	equal(t, within(t, 400, func() int { return minimumIncompatibility(nums, 8) }), 8)
	equal(t, within(t, 400, func() int { return minimumIncompatibility(nums, 16) }), 0)
}

func line16() []int {
	nums := make([]int, 16)
	for i := range nums {
		nums[i] = 16 - i
	}
	return nums
}
