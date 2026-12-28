package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, closestToTarget([]int{9, 12, 3, 7, 15}, 5), 2)
	equal(t, closestToTarget([]int{1000000, 1000000, 1000000}, 1), 999999)
	equal(t, closestToTarget([]int{1, 2, 4, 8, 16}, 0), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		limit := r.pick(7, 60, 1000000)
		arr, target := r.ints(r.between(1, 12), 1, limit), r.between(0, limit)
		want := math.MaxInt
		for i := range arr {
			value := arr[i]
			for _, x := range arr[i:] {
				value &= x
				want = min(want, max(value-target, target-value))
			}
		}
		equal(t, closestToTarget(arr, target), want, arr, target)
	}
}

func TestLarge(t *testing.T) {
	arr := make([]int, 100000)
	for i := range arr {
		arr[i] = 1<<19 - 1 - 1<<(i%19)
	}
	equal(t, within(t, 60, func() int { return closestToTarget(arr, 0) }), 0)
	for i := range arr {
		arr[i] = 1000000
	}
	equal(t, within(t, 60, func() int { return closestToTarget(arr, 10000000) }), 9000000)
}
