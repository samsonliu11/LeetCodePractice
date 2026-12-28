package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, largestComponentSize([]int{4, 6, 15, 35}), 4)
	equal(t, largestComponentSize([]int{20, 50, 9, 63}), 2)
	equal(t, largestComponentSize([]int{2, 3, 6, 7, 4, 12, 21, 39}), 8)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	divide := func(a, b int) int {
		for b != 0 {
			a, b = b, a%b
		}
		return a
	}
	for range 2000 {
		limit := r.between(1, 60)
		nums := r.Perm(limit)[:r.between(1, min(limit, 12))]
		for i := range nums {
			nums[i]++
		}
		seen, want := map[int]bool{}, 0
		var visit func(int) int
		visit = func(a int) int {
			seen[a] = true
			count := 1
			for _, b := range nums {
				if !seen[b] && divide(a, b) > 1 {
					count += visit(b)
				}
			}
			return count
		}
		for _, a := range nums {
			if !seen[a] {
				want = max(want, visit(a))
			}
		}
		equal(t, largestComponentSize(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	even := make([]int, 20000)
	for i := range even {
		even[i] = 100000 - 2*i
	}
	equal(t, within(t, 100, func() int { return largestComponentSize(even) }), 20000)
	equal(t, largestComponentSize([]int{1}), 1)
	equal(t, largestComponentSize([]int{1, 99991, 99989}), 1)
}
