package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minReverseOperations(4, 0, []int{1, 2}, 4), []int{0, -1, -1, 1})
	equal(t, minReverseOperations(5, 0, []int{2, 4}, 3), []int{0, -1, -1, -1, -1})
	equal(t, minReverseOperations(4, 2, []int{0, 1, 3}, 1), []int{-1, -1, 0, -1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		n := r.between(1, 14)
		order := r.Perm(n)
		p, banned, k := order[0], order[1:r.between(1, n)], r.between(1, n)
		want := make([]int, n)
		for i := range want {
			want[i] = -1
		}
		want[p] = 0
		for step := 0; step < n; step++ {
			for i := range n {
				for s := 0; want[i] == step && s+k <= n; s++ {
					if to := 2*s + k - 1 - i; s <= i && i < s+k && want[to] < 0 && !slices.Contains(banned, to) {
						want[to] = step + 1
					}
				}
			}
		}
		equal(t, minReverseOperations(n, p, banned, k), want, n, p, banned, k)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	for _, k := range []int{2, 3, 1000, 50000, 99999} {
		got := within(t, 100, func() []int { return minReverseOperations(n, 0, nil, k) })
		equal(t, got[k-1], 1)
	}
	got := minReverseOperations(n, 0, nil, 2)
	equal(t, got[n-1], n-1)
	equal(t, minReverseOperations(n, n-1, nil, n)[0], 1)
}
