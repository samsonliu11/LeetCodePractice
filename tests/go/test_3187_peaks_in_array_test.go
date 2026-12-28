package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countOfPeaks([]int{3, 1, 4, 2, 5}, [][]int{{2, 3, 4}, {1, 0, 4}}), []int{0})
	equal(t, countOfPeaks([]int{4, 1, 4, 2, 1, 5}, [][]int{{2, 2, 4}, {1, 0, 2}, {1, 0, 4}}), []int{0, 1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n, limit := r.between(3, 9), r.pick(3, 100000)
		nums, queries := r.ints(n, 1, limit), make([][]int, 12)
		values, want := slices.Clone(nums), []int{}
		for i := range queries {
			if r.Intn(2) == 0 {
				at, value := r.Intn(n), r.between(1, limit)
				queries[i] = []int{2, at, value}
				values[at] = value
				continue
			}
			low := r.Intn(n)
			high := r.between(low, n-1)
			queries[i] = []int{1, low, high}
			count := 0
			for j := low + 1; j < high; j++ {
				if values[j] > max(values[j-1], values[j+1]) {
					count++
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
		nums[i], queries[i] = 1+i%2, []int{1, 0, n - 1}
		if i%2 == 1 {
			queries[i] = []int{2, i, 1}
		}
	}
	got := within(t, 200, func() []int { return countOfPeaks(nums, queries) })
	for i, count := range got {
		equal(t, count, n/2-1-min(i, n/2-1))
	}
}
