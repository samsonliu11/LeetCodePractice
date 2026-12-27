package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, handleQuery([]int{1, 0, 1}, []int{0, 0, 0}, [][]int{{1, 1, 1}, {2, 1, 0}, {3, 0, 0}}), []int64{3})
	equal(t, handleQuery([]int{1}, []int{5}, [][]int{{2, 0, 0}, {3, 0, 0}}), []int64{5})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(1, 12)
		a, b, queries := r.ints(n, 0, 1), r.ints(n, 0, 9), make([][]int, 25)
		for i := range queries {
			switch r.Intn(3) {
			case 0:
				left := r.Intn(n)
				queries[i] = []int{1, left, r.between(left, n-1)}
			case 1:
				queries[i] = []int{2, r.between(0, 5), 0}
			default:
				queries[i] = []int{3, 0, 0}
			}
		}
		got := handleQuery(slices.Clone(a), slices.Clone(b), queries)
		var want []int64
		for _, q := range queries {
			switch q[0] {
			case 1:
				for i := q[1]; i <= q[2]; i++ {
					a[i] ^= 1
				}
			case 2:
				for i := range b {
					b[i] += a[i] * q[1]
				}
			default:
				sum := 0
				for _, x := range b {
					sum += x
				}
				want = append(want, int64(sum))
			}
		}
		equal(t, got, want, queries)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	queries := make([][]int, n)
	for i := range queries {
		queries[i] = [][]int{{1, 1, n - 2}, {2, 1000000, 0}, {3, 0, 0}}[i%3]
	}
	got := within(t, 300, func() []int64 { return handleQuery(r.ints(n, 1, 1), r.ints(n, 1000000000, 1000000000), queries) })
	equal(t, len(got), 33333)
	equal(t, got[0], int64(n*1000000000+2*1000000))
	equal(t, got[1], int64(n*1000000000+2*1000000+n*1000000))
}
