package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, findMaximumElegance([][]int{{3, 2}, {5, 1}, {10, 1}}, 2), int64(17))
	equal(t, findMaximumElegance([][]int{{3, 1}, {3, 1}, {2, 2}, {5, 3}}, 3), int64(19))
	equal(t, findMaximumElegance([][]int{{1, 1}, {2, 1}, {3, 1}}, 3), int64(7))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(1, 10)
		items, k := make([][]int, n), r.between(1, n)
		limit := r.pick(5, 30, 1000000000)
		for i := range items {
			items[i] = []int{r.between(1, limit), r.between(1, n)}
		}
		want := 0
		for mask := range 1 << n {
			if bits.OnesCount(uint(mask)) != k {
				continue
			}
			sum, kinds := 0, 0
			for i, item := range items {
				if mask>>i&1 == 1 {
					sum += item[0]
					kinds |= 1 << item[1]
				}
			}
			count := bits.OnesCount(uint(kinds))
			want = max(want, sum+count*count)
		}
		equal(t, findMaximumElegance(items, k), int64(want), items, k)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	items := make([][]int, n)
	for i := range items {
		items[i] = []int{1000000000, max(1, i-n/2)}
	}
	equal(t, within(t, 100, func() int64 { return findMaximumElegance(items, n) }), int64(100000000000000+49999*49999))
	equal(t, within(t, 100, func() int64 { return findMaximumElegance(items, n/2) }), int64(50000000000000+49999*49999))
}
