package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, componentValue([]int{6, 2, 2, 2, 6}, [][]int{{0, 1}, {1, 2}, {1, 3}, {3, 4}}), 2)
	equal(t, componentValue([]int{2}, [][]int{}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 9)
		nums, edges := r.ints(n, 1, r.between(1, 4)), r.tree(n)
		want := 0
		for mask := range 1 << len(edges) {
			label := make([]int, n)
			for v := range label {
				label[v] = v
			}
			cuts := 0
			for i, e := range edges {
				if mask>>i&1 == 1 {
					cuts++
					continue
				}
				a, b := label[e[0]], label[e[1]]
				for v := range label {
					if label[v] == a {
						label[v] = b
					}
				}
			}
			sums := map[int]int{}
			for v, l := range label {
				sums[l] += nums[v]
			}
			distinct := map[int]bool{}
			for _, s := range sums {
				distinct[s] = true
			}
			if len(distinct) == 1 {
				want = max(want, cuts)
			}
		}
		equal(t, componentValue(nums, edges), want, nums, edges)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 20000
	for _, value := range []int{1, 50} {
		for _, edges := range [][][]int{line(n), star(n), r.tree(n)} {
			equal(t, within(t, 200, func() int { return componentValue(r.ints(n, value, value), edges) }), n-1)
		}
	}
	within(t, 200, func() int { return componentValue(r.ints(n, 1, 50), line(n)) })
}
