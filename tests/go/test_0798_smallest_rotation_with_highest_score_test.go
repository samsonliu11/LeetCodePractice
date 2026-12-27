package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, bestRotation([]int{2, 3, 1, 4, 0}), 3)
	equal(t, bestRotation([]int{1, 3, 0, 2, 4}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 5000; round++ {
		n := r.between(1, 12)
		nums, want, most := r.ints(n, 0, n-1), 0, -1
		for k := range nums {
			score := 0
			for i := range nums {
				if nums[(i+k)%n] <= i {
					score++
				}
			}
			if score > most {
				want, most = k, score
			}
		}
		equal(t, bestRotation(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = (i + 77777) % n
	}
	equal(t, within(t, 20, func() int { return bestRotation(nums) }), n-77777)
}
