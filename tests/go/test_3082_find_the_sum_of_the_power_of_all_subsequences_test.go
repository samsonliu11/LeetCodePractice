package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, sumOfPower([]int{1, 2, 3}, 3), 6)
	equal(t, sumOfPower([]int{2, 3, 3}, 5), 4)
	equal(t, sumOfPower([]int{1, 2, 3}, 7), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1000; round++ {
		nums, k, want := r.ints(r.between(1, 8), 1, r.pick(3, 9)), r.between(1, 15), 0
		for outer := range 1 << len(nums) {
			for inner := range outer + 1 {
				if inner&^outer != 0 {
					continue
				}
				sum := 0
				for i, x := range nums {
					sum += x * (inner >> i & 1)
				}
				if sum == k {
					want++
				}
			}
		}
		equal(t, sumOfPower(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, sumOfPower(r.ints(100, 1, 1), 100), 1)
	equal(t, sumOfPower(r.ints(100, 10000, 10000), 100), 0)
	power := 100
	for range 99 {
		power = power * 2 % 1_000_000_007
	}
	equal(t, within(t, 20, func() int { return sumOfPower(r.ints(100, 100, 100), 100) }), power)
}
