package solution

import (
	"fmt"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countSubMultisets([]int{1, 2, 2, 3}, 6, 6), 1)
	equal(t, countSubMultisets([]int{2, 1, 4, 2, 7}, 1, 5), 7)
	equal(t, countSubMultisets([]int{1, 2, 1, 3, 5, 2}, 3, 5), 9)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		nums := r.ints(r.between(1, 10), 0, r.pick(2, 4, 12))
		low := r.between(0, 30)
		high := r.between(low, 40)
		seen := map[string]bool{}
		for mask := range 1 << len(nums) {
			var chosen []int
			sum := 0
			for i, x := range nums {
				if mask>>i&1 == 1 {
					chosen = append(chosen, x)
					sum += x
				}
			}
			if low <= sum && sum <= high {
				slices.Sort(chosen)
				seen[fmt.Sprint(chosen)] = true
			}
		}
		equal(t, countSubMultisets(nums, low, high), len(seen), nums, low, high)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 300, func() int { return countSubMultisets(r.ints(20000, 1, 1), 0, 20000) }), 20001)
	equal(t, countSubMultisets(r.ints(20000, 0, 0), 0, 0), 20001)
	equal(t, countSubMultisets([]int{20000}, 1, 19999), 0)
	var varied []int
	for x := 1; x < 200; x++ {
		varied = append(varied, x)
	}
	power := 1
	for range varied {
		power = power * 2 % 1_000_000_007
	}
	equal(t, within(t, 300, func() int { return countSubMultisets(varied, 0, 20000) }), power)
}
