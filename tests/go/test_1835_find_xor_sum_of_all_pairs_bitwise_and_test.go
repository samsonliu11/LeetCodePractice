package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, getXORSum([]int{1, 2, 3}, []int{6, 5}), 0)
	equal(t, getXORSum([]int{12}, []int{4}), 4)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		a, b, want := r.ints(r.between(1, 6), 0, r.pick(7, 1000000000)), r.ints(r.between(1, 6), 0, 1000000000), 0
		for _, x := range a {
			for _, y := range b {
				want ^= x & y
			}
		}
		equal(t, getXORSum(a, b), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	a := r.ints(99999, 1000000000, 1000000000)
	equal(t, within(t, 20, func() int { return getXORSum(a, a) }), 1000000000)
}
