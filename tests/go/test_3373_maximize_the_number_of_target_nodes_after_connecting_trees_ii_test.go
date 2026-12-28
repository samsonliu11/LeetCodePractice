package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxTargetNodes([][]int{{0, 1}, {0, 2}, {2, 3}, {2, 4}}, [][]int{{0, 1}, {0, 2}, {0, 3}, {2, 7}, {1, 4}, {4, 5}, {4, 6}}), []int{8, 7, 7, 8, 8})
	equal(t, maxTargetNodes([][]int{{0, 1}, {0, 2}, {0, 3}, {0, 4}}, [][]int{{0, 1}, {1, 2}, {2, 3}}), []int{3, 6, 6, 6, 6})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 150 {
		n, m := r.between(2, 7), r.between(2, 7)
		a, b := r.tree(n), r.tree(m)
		want := make([]int, n)
		for u := range n {
			for v := range m {
				joined := append(clone2(a), shift(b, n)...)
				joined = append(joined, []int{u, n + v})
				count := 0
				for _, d := range distances(n+m, joined)[u] {
					count += 1 - d%2
				}
				want[u] = max(want[u], count)
			}
		}
		equal(t, maxTargetNodes(a, b), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	got := within(t, 150, func() []int { return maxTargetNodes(line(n), star(n)) })
	for _, count := range got {
		equal(t, count, n/2+n-1)
	}
	got = within(t, 150, func() []int { return maxTargetNodes(star(n), line(n)) })
	equal(t, got[0], 1+n/2)
	equal(t, got[1], n-1+n/2)
}
