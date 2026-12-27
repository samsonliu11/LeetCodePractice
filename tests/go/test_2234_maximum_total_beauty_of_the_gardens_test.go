package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maximumBeauty([]int{1, 3, 1, 1}, int64(7), 6, 12, 1), int64(14))
	equal(t, maximumBeauty([]int{2, 4, 5, 3}, int64(10), 5, 2, 6), int64(30))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		flowers := r.ints(r.between(1, 4), 1, 6)
		extra, target, full, partial := r.between(1, 14), r.between(1, 7), r.between(1, 9), r.between(1, 9)
		want := 0
		var plant func(i, left, complete, lowest int)
		plant = func(i, left, complete, lowest int) {
			if i == len(flowers) {
				if complete == len(flowers) {
					lowest = 0
				}
				want = max(want, complete*full+lowest*partial)
				return
			}
			for add := range left + 1 {
				if f := flowers[i] + add; f >= target {
					plant(i+1, left-add, complete+1, lowest)
				} else {
					plant(i+1, left-add, complete, min(lowest, f))
				}
			}
		}
		plant(0, extra, 0, 1000)
		equal(t, maximumBeauty(flowers, int64(extra), target, full, partial), int64(want), flowers, extra, target, full, partial)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	ones := newRandom().ints(n, 1, 1)
	equal(t, within(t, 200, func() int64 { return maximumBeauty(ones, 10000000000, n, n, 1) }), int64(n*n))
	equal(t, within(t, 200, func() int64 { return maximumBeauty(ones, 10000000000, n, 1, n) }), int64(n-1+(n-1)*n))
}
