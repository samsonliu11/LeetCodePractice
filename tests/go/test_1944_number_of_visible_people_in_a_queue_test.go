package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, canSeePersonsCount([]int{10, 6, 8, 5, 11, 9}), []int{3, 1, 2, 1, 1, 0})
	equal(t, canSeePersonsCount([]int{5, 1, 2, 3, 10}), []int{4, 1, 1, 1, 0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		heights := r.Perm(r.between(1, 14))
		want := make([]int, len(heights))
		for i := range heights {
			heights[i]++
		}
		for i := range heights {
			for j := i + 1; j < len(heights); j++ {
				blocked := false
				for _, h := range heights[i+1 : j] {
					blocked = blocked || h > min(heights[i], heights[j])
				}
				if !blocked {
					want[i]++
				}
			}
		}
		equal(t, canSeePersonsCount(heights), want, heights)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	heights := make([]int, n)
	for i := range heights {
		heights[i] = i
	}
	heights[0] = n
	got := within(t, 100, func() []int { return canSeePersonsCount(heights) })
	equal(t, got[0], n-1)
	equal(t, got[n-1], 0)
}
