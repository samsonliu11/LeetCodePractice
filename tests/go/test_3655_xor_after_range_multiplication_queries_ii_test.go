package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, xorAfterQueries([]int{1, 1, 1}, [][]int{{0, 2, 1, 4}}), 4)
	equal(t, xorAfterQueries([]int{2, 3, 1, 5, 4}, [][]int{{1, 4, 2, 3}, {0, 2, 1, 2}}), 31)
	equal(t, xorAfterQueries([]int{1000000000}, [][]int{{0, 0, 1, 100000}}), 999300007)
}

func reference(nums []int, queries [][]int) int {
	values, result := slices.Clone(nums), 0
	for _, q := range queries {
		for i := q[0]; i <= q[1]; i += q[2] {
			values[i] = values[i] * q[3] % 1000000007
		}
	}
	for _, x := range values {
		result ^= x
	}
	return result
}

// ask returns random queries whose steps do not exceed longest.
func ask(r random, n, q, longest, top int) [][]int {
	queries := make([][]int, q)
	for i := range queries {
		l := r.Intn(n)
		queries[i] = []int{l, r.between(l, n-1), r.between(1, longest), r.between(1, top)}
	}
	return queries
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		// Many queries per step exercise the shared pass, few the direct updates.
		n := r.between(1, 20)
		nums := r.ints(n, 1, r.pick(5, 1000000000))
		queries := ask(r, n, r.between(1, r.pick(4, 60)), r.pick(1, n), r.pick(3, 100000))
		original := slices.Clone(nums)
		equal(t, xorAfterQueries(nums, queries), reference(nums, queries), nums, queries)
		equal(t, nums, original)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	nums := r.ints(n, 1, 1000000000)
	dense := make([][]int, n)
	for i := range dense {
		dense[i] = []int{0, n - 1, 1, 1}
	}
	dense[n/2][3] = 2
	double := 0
	for _, x := range nums {
		double ^= x * 2 % 1000000007
	}
	equal(t, within(t, 800, func() int { return xorAfterQueries(nums, dense) }), double)
	// Step s gets 2s full-range queries, where both strategies cost about the same.
	worst := make([][]int, 0, n)
	for step := 1; len(worst) < n; step++ {
		for l := 0; l < 2*step && len(worst) < n; l++ {
			worst = append(worst, []int{l % step, n - 1, step, r.between(1, 100000)})
		}
	}
	within(t, 1500, func() int { return xorAfterQueries(nums, worst) })
	medium := ask(r, 20000, 5000, 200, 100000)
	equal(t, xorAfterQueries(nums[:20000], medium), reference(nums[:20000], medium))
}
