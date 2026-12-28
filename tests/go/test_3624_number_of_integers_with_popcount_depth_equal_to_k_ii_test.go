package solution

import (
	"slices"
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, popcountDepth([]int64{2, 4}, [][]int64{{1, 0, 1, 1}, {2, 1, 1}, {1, 0, 1, 0}}), []int{2, 1})
	equal(t, popcountDepth([]int64{3, 5, 6}, [][]int64{{1, 0, 2, 2}, {2, 1, 4}, {1, 1, 2, 1}, {1, 0, 1, 0}}), []int{3, 1, 0})
	equal(t, popcountDepth([]int64{1, 2}, [][]int64{{1, 0, 1, 1}, {2, 0, 3}, {1, 0, 0, 1}, {1, 0, 0, 2}}), []int{1, 0, 1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	value := func() int64 {
		return 1 + r.Int63n(int64(r.pick(4, 300, 1000000000000000)))
	}
	for range 1500 {
		n := r.between(1, 9)
		nums, queries := make([]int64, n), make([][]int64, 12)
		for i := range nums {
			nums[i] = value()
		}
		values, want := slices.Clone(nums), []int{}
		for i := range queries {
			at := r.Intn(n)
			if r.Intn(2) == 0 {
				queries[i] = []int64{2, int64(at), value()}
				values[at] = queries[i][2]
				continue
			}
			high, k := r.between(at, n-1), r.between(0, 5)
			queries[i] = []int64{1, int64(at), int64(high), int64(k)}
			count := 0
			for _, x := range values[at : high+1] {
				steps := 0
				for ; x != 1; steps++ {
					x = int64(strings.Count(strconv.FormatInt(x, 2), "1"))
				}
				if steps == k {
					count++
				}
			}
			want = append(want, count)
		}
		equal(t, popcountDepth(nums, queries), want, nums, queries)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums, queries := make([]int64, n), make([][]int64, n)
	for i := range n {
		nums[i], queries[i] = 1<<49-1, []int64{1, 0, int64(n - 1), 4}
		if i%2 == 1 {
			queries[i] = []int64{2, int64(i), 127}
		}
	}
	// 49 = 0b110001 takes three more steps, as does 7.
	got := within(t, 200, func() []int { return popcountDepth(nums, queries) })
	equal(t, got[len(got)-1], n)
}
