package solution

import (
	"slices"
	"testing"
)

func subsetSums(values []int) []int {
	sums := []int{0}
	for _, x := range values {
		for _, sum := range slices.Clone(sums) {
			sums = append(sums, sum+x)
		}
	}
	return sums
}

func check(t *testing.T, n int, sums []int) {
	t.Helper()
	input := slices.Clone(sums)
	got := recoverArray(n, sums)
	equal(t, len(got), n)
	equal(t, sorted(subsetSums(got)), sorted(input), got)
	equal(t, sums, input)
}

func TestExamples(t *testing.T) {
	check(t, 3, []int{-3, -2, -1, 0, 0, 1, 2, 3})
	check(t, 2, []int{0, 0, 0, 0})
	check(t, 4, []int{0, 0, 5, 5, 4, -1, 4, 9, 9, -1, 4, 3, 4, 8, 3, 8})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 7)
		limit := r.pick(1, 3, 20, 1400)
		sums := subsetSums(r.ints(n, -limit, limit))
		r.Shuffle(len(sums), func(i, j int) { sums[i], sums[j] = sums[j], sums[i] })
		check(t, n, sums)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, limit := range []int{0, 1, 600} {
		sums := subsetSums(r.ints(15, -limit, limit))
		r.Shuffle(len(sums), func(i, j int) { sums[i], sums[j] = sums[j], sums[i] })
		within(t, 50, func() []int { return recoverArray(15, sums) })
		check(t, 15, sums)
	}
	check(t, 1, []int{-10000, 0})
}
