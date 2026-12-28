package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxEqualFreq([]int{2, 2, 1, 1, 5, 3, 3, 5}), 7)
	equal(t, maxEqualFreq([]int{1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5}), 13)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		nums := r.ints(r.between(2, 13), 1, r.between(1, 5))
		want := 0
		for size := 1; size <= len(nums); size++ {
			for drop := range size {
				counts := map[int]int{}
				for i, x := range nums[:size] {
					if i != drop {
						counts[x]++
					}
				}
				seen := map[int]bool{}
				for _, c := range counts {
					seen[c] = true
				}
				if len(seen) <= 1 {
					want = size
				}
			}
		}
		equal(t, maxEqualFreq(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	same, distinct := make([]int, n), make([]int, n)
	for i := range n {
		same[i], distinct[i] = 100000, i+1
	}
	equal(t, within(t, 50, func() int { return maxEqualFreq(same) }), n)
	equal(t, within(t, 50, func() int { return maxEqualFreq(distinct) }), n)
	for i := range n {
		distinct[i] = i%50000 + 1
	}
	equal(t, maxEqualFreq(distinct), n-1)
}
