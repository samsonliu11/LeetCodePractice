package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numberOfPairs([]int{3, 2, 5}, []int{2, 2, 1}, 1), int64(3))
	equal(t, numberOfPairs([]int{3, -1}, []int{-2, 2}, -1), int64(0))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n, top := r.between(2, 12), r.pick(3, 10000)
		a, b, diff := r.ints(n, -top, top), r.ints(n, -top, top), r.between(-top, top)
		want := int64(0)
		for j := range n {
			for i := range j {
				if a[i]-a[j] <= b[i]-b[j]+diff {
					want++
				}
			}
		}
		equal(t, numberOfPairs(a, b, diff), want, a, b, diff)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	low, high := r.ints(n, -10000, -10000), r.ints(n, 10000, 10000)
	for _, input := range [][2][]int{{low, high}, {high, low}} {
		equal(t, within(t, 200, func() int64 { return numberOfPairs(input[0], input[1], 10000) }), int64(n)*(n-1)/2)
		equal(t, within(t, 200, func() int64 { return numberOfPairs(input[0], input[1], -10000) }), int64(0))
	}
}
