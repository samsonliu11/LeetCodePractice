package solution

import (
	"fmt"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumTotalCost([]int{1, 2, 3, 4, 5}, []int{1, 2, 3, 4, 5}), int64(10))
	equal(t, minimumTotalCost([]int{2, 2, 2, 1, 3}, []int{1, 2, 2, 3, 3}), int64(10))
	equal(t, minimumTotalCost([]int{1, 2, 2}, []int{1, 2, 2}), int64(-1))
}

// cheapest relaxes the swap graph over all arrangements of the first array.
func cheapest(nums1, nums2 []int) int64 {
	n := len(nums1)
	cost := map[string]int{fmt.Sprint(nums1): 0}
	queue := [][]int{nums1}
	want := int64(-1)
	for head := 0; head < len(queue); head++ {
		at := queue[head]
		here := cost[fmt.Sprint(at)]
		valid := true
		for i := range n {
			valid = valid && at[i] != nums2[i]
		}
		if valid && (want < 0 || int64(here) < want) {
			want = int64(here)
		}
		for i := range n {
			for j := range i {
				next := slices.Clone(at)
				next[i], next[j] = next[j], next[i]
				key := fmt.Sprint(next)
				if old, found := cost[key]; !found || here+i+j < old {
					cost[key] = here + i + j
					queue = append(queue, next)
				}
			}
		}
	}
	return want
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 300 {
		n := r.between(1, 6)
		limit := r.between(1, min(n, 4))
		a, b := r.ints(n, 1, limit), r.ints(n, 1, limit)
		for i := range a {
			if r.Intn(2) == 0 {
				b[i] = a[i]
			}
		}
		equal(t, minimumTotalCost(a, b), cheapest(a, b), a, b)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	a, b := make([]int, n), make([]int, n)
	for i := range n {
		a[i], b[i] = i+1, i+1
	}
	equal(t, within(t, 20, func() int64 { return minimumTotalCost(a, b) }), int64(n*(n-1)/2))
	for i := range n {
		a[i], b[i] = 1, 1
	}
	equal(t, minimumTotalCost(a, b), int64(-1))
	for i := range n / 2 {
		a[i], b[i] = 2, 3
	}
	equal(t, minimumTotalCost(a, b), int64(n*(n-1)/2))
}
