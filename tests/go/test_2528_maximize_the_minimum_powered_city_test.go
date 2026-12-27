package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxPower([]int{1, 2, 4, 5, 0}, 1, 2), int64(5))
	equal(t, maxPower([]int{4, 4, 4, 4}, 0, 3), int64(4))
}

func TestRandom(t *testing.T) {
	random := newRandom()
	for round := 0; round < 1500; round++ {
		n := random.between(1, 5)
		stations, r, k := random.ints(n, 0, 5), random.between(0, n-1), random.between(0, 5)
		want := 0
		current := slices.Clone(stations)
		var build func(i, left int)
		build = func(i, left int) {
			if i < n {
				for add := range left + 1 {
					current[i] += add
					build(i+1, left-add)
					current[i] -= add
				}
				return
			}
			lowest := 1 << 30
			for city := range n {
				power := 0
				for j := max(0, city-r); j <= min(n-1, city+r); j++ {
					power += current[j]
				}
				lowest = min(lowest, power)
			}
			want = max(want, lowest)
		}
		build(0, k)
		equal(t, maxPower(stations, r, k), int64(want), stations, r, k)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	zeros := make([]int, n)
	equal(t, within(t, 300, func() int64 { return maxPower(zeros, 0, 1000000000) }), int64(10000))
	equal(t, within(t, 300, func() int64 { return maxPower(zeros, n-1, 1000000000) }), int64(1000000000))
	mixed := newRandom().ints(n, 0, 100000)
	within(t, 300, func() int64 { return maxPower(mixed, 700, 1000000000) })
}
