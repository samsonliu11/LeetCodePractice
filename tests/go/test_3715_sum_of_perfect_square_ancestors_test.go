package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, sumOfAncestors(3, [][]int{{0, 1}, {1, 2}}, []int{2, 8, 2}), int64(3))
	equal(t, sumOfAncestors(3, [][]int{{0, 1}, {0, 2}}, []int{1, 2, 4}), int64(1))
	equal(t, sumOfAncestors(4, [][]int{{0, 1}, {0, 2}, {1, 3}}, []int{1, 2, 9, 4}), int64(2))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1000 {
		n := r.between(1, 12)
		edges, nums := r.tree(n), r.ints(n, 1, r.pick(9, 50, 400))
		between := distances(n, edges)
		want := int64(0)
		for v := range n {
			for a := range n {
				// Ancestors lie on the path to the root.
				if a != v && between[0][a]+between[a][v] == between[0][v] {
					root := 1
					for root*root < nums[a]*nums[v] {
						root++
					}
					if root*root == nums[a]*nums[v] {
						want++
					}
				}
			}
		}
		equal(t, sumOfAncestors(n, edges, nums), want, edges, nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		root := i%316 + 1
		nums[i] = root * root
	}
	equal(t, within(t, 150, func() int64 { return sumOfAncestors(n, line(n), nums) }), int64(n*(n-1)/2))
	equal(t, within(t, 150, func() int64 { return sumOfAncestors(n, star(n), nums) }), int64(n-1))
	equal(t, sumOfAncestors(1, nil, nums[:1]), int64(0))
}
