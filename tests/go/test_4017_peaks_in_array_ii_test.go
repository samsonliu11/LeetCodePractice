package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countOfPeaks([]int{1, 3, 2, 4}, [][]int{{1, 0, 3}, {2, 1, 1}, {1, 0, 3}}), []int64{2, 0})
	equal(t, countOfPeaks([]int{9, 8, 9, 8}, [][]int{{1, 1, 3}, {2, 2, 1}, {1, 0, 2}}), []int64{1, 0})
	equal(t, countOfPeaks([]int{3, 6, 2, 7, 1}, [][]int{{1, 1, 3}, {2, 3, 0}, {1, 0, 4}}), []int64{0, 3})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n, limit := r.between(3, 10), r.pick(3, 100000)
		nums, queries := r.ints(n, 0, limit), make([][]int, 12)
		values, want := slices.Clone(nums), []int64{}
		for i := range queries {
			if r.Intn(2) == 0 {
				at, value := r.Intn(n), r.between(0, limit)
				queries[i] = []int{2, at, value}
				values[at] = value
				continue
			}
			low := r.Intn(n - 1)
			high := r.between(low+1, n-1)
			queries[i] = []int{1, low, high}
			count := int64(0)
			for a := low; a <= high; a++ {
				for b := a + 2; b <= high; b++ {
					for k := a + 1; k < b; k++ {
						if values[k] > max(values[k-1], values[k+1]) {
							count++
							break
						}
					}
				}
			}
			want = append(want, count)
		}
		equal(t, countOfPeaks(nums, queries), want, nums, queries)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums, queries := make([]int, n), make([][]int, n)
	for i := range n {
		nums[i], queries[i] = i%2, []int{1, 0, n - 1}
		if i%2 == 1 && i < n-1 {
			queries[i] = []int{2, i, 0}
		}
	}
	got := within(t, 400, func() []int64 { return countOfPeaks(nums, queries) })
	// Every subarray of length 4 or more has an inner peak, as do half of those of length 3.
	equal(t, got[0], int64((n-3)*(n-2)/2+(n-2)/2))
	equal(t, got[n/2-1], int64(0))
}
