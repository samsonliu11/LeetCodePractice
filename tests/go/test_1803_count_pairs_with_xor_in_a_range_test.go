package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countPairs([]int{1, 4, 2, 7}, 2, 6), 6)
	equal(t, countPairs([]int{9, 8, 4, 2, 1}, 5, 14), 8)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 400; round++ {
		top := r.pick(4, 40, 20000)
		nums, low := r.ints(r.between(1, 14), 1, top), r.between(1, top)
		high, want := r.between(low, top), 0
		for i := range nums {
			for j := range i {
				if x := nums[i] ^ nums[j]; low <= x && x <= high {
					want++
				}
			}
		}
		equal(t, countPairs(nums, low, high), want, nums, low, high)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums := r.ints(20000, 1, 20000)
	equalPairs := map[int]int{}
	same := 0
	for _, x := range nums {
		same += equalPairs[x]
		equalPairs[x]++
	}
	above := 0
	for _, x := range nums {
		for y := 20001; y < 1<<15; y++ {
			above += equalPairs[x^y]
		}
	}
	equal(t, within(t, 50, func() int { return countPairs(nums, 1, 20000) }), 20000*19999/2-same-above/2)
	equal(t, countPairs(r.ints(20000, 5, 5), 1, 20000), 0)
}
