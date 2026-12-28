package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxRunTime(2, []int{3, 3, 3}), int64(4))
	equal(t, maxRunTime(2, []int{1, 1, 1, 1}), int64(2))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		m := r.between(1, 7)
		n, batteries := r.between(1, m), r.ints(m, 1, r.pick(3, 12))
		// Always drain the n fullest batteries for one minute.
		left, want := slices.Clone(batteries), int64(0)
		for {
			slices.Sort(left)
			if left[m-n] == 0 {
				break
			}
			for i := m - n; i < m; i++ {
				left[i]--
			}
			want++
		}
		input := slices.Clone(batteries)
		equal(t, maxRunTime(n, batteries), want, n, batteries)
		equal(t, batteries, input)
	}
}

func TestLarge(t *testing.T) {
	batteries := make([]int, 100000)
	for i := range batteries {
		batteries[i] = 1000000000
	}
	equal(t, within(t, 100, func() int64 { return maxRunTime(1, batteries) }), int64(100000000000000))
	equal(t, within(t, 100, func() int64 { return maxRunTime(100000, batteries) }), int64(1000000000))
	batteries[0] = 1
	equal(t, maxRunTime(100000, batteries), int64(1))
}
