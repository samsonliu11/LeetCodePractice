package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numberOfGoodSubsets([]int{1, 2, 3, 4}), 6)
	equal(t, numberOfGoodSubsets([]int{4, 2, 3, 15}), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		nums, want := r.ints(r.between(1, 10), 1, r.pick(6, 30)), 0
		for mask := range 1 << len(nums) {
			product := 1
			for i, x := range nums {
				if mask>>i&1 == 1 {
					product *= x
				}
			}
			good := product > 1
			for p := 2; p < 30; p++ {
				good = good && product%(p*p) != 0
			}
			if good {
				want++
			}
		}
		equal(t, numberOfGoodSubsets(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 50, func() int { return numberOfGoodSubsets(r.ints(100000, 1, 1)) }), 0)
	equal(t, numberOfGoodSubsets(r.ints(100000, 29, 29)), 100000)
	within(t, 50, func() int { return numberOfGoodSubsets(r.ints(100000, 1, 30)) })
}
