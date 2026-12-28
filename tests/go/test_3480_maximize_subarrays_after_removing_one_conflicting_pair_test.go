package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxSubarrays(4, [][]int{{2, 3}, {1, 4}}), int64(9))
	equal(t, maxSubarrays(5, [][]int{{1, 2}, {2, 5}, {3, 5}}), int64(12))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(2, 9)
		pairs := make([][]int, r.between(1, 2*n))
		for i := range pairs {
			row := r.Perm(n)
			pairs[i] = []int{row[0] + 1, row[1] + 1}
		}
		want := int64(0)
		for removed := range pairs {
			count := int64(0)
			for left := 1; left <= n; left++ {
				for right := left; right <= n; right++ {
					valid := true
					for i, pair := range pairs {
						a, b := min(pair[0], pair[1]), max(pair[0], pair[1])
						valid = valid && (i == removed || a < left || b > right)
					}
					if valid {
						count++
					}
				}
			}
			want = max(want, count)
		}
		equal(t, maxSubarrays(n, pairs), want, n, pairs)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	var pairs [][]int
	for i := 1; i < n; i++ {
		pairs = append(pairs, []int{i + 1, i})
	}
	// Only single elements remain, and one more pair.
	equal(t, within(t, 20, func() int64 { return maxSubarrays(n, pairs) }), int64(n+1))
	pairs = append(pairs, pairs...)
	equal(t, within(t, 20, func() int64 { return maxSubarrays(n, pairs) }), int64(n))
	equal(t, maxSubarrays(n, [][]int{{1, n}}), int64(5000050000))
}
