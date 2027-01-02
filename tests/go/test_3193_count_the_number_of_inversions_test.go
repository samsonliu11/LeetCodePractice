package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numberOfPermutations(3, [][]int{{2, 2}, {0, 0}}), 2)
	equal(t, numberOfPermutations(3, [][]int{{2, 2}, {1, 1}, {0, 0}}), 1)
	equal(t, numberOfPermutations(2, [][]int{{0, 0}, {1, 0}}), 1)
	equal(t, numberOfPermutations(2, [][]int{{1, 400}}), 0)
	equal(t, numberOfPermutations(2, [][]int{{0, 1}, {1, 1}}), 0)
	equal(t, numberOfPermutations(3, [][]int{{1, 1}, {2, 0}}), 0)
}

func TestExhaustive(t *testing.T) {
	r := newRandom()
	for n := 2; n <= 7; n++ {
		// Tabulate the prefix inversion counts of every permutation.
		var all [][]int
		items := make([]int, n)
		for i := range items {
			items[i] = i
		}
		permute(items, func(perm []int) {
			counts, total := make([]int, n), 0
			for j := range perm {
				for i := range j {
					if perm[i] > perm[j] {
						total++
					}
				}
				counts[j] = total
			}
			all = append(all, counts)
		})
		for range 300 {
			// Mostly satisfiable requirements, taken from one permutation.
			model := all[r.Intn(len(all))]
			ends := r.Perm(n - 1)[:r.between(0, n-1)]
			var requirements [][]int
			for _, end := range append(ends, n-1) {
				count := model[end]
				if r.Intn(8) == 0 {
					count = r.between(0, n*(n-1)/2+1)
				}
				requirements = append(requirements, []int{end, count})
			}
			want := 0
			for _, counts := range all {
				matches := true
				for _, q := range requirements {
					matches = matches && counts[q[0]] == q[1]
				}
				if matches {
					want++
				}
			}
			equal(t, numberOfPermutations(n, requirements), want, n, requirements)
		}
	}
}

func TestLarge(t *testing.T) {
	const n, mod = 300, 1000000007
	// Plain recurrence over the insertion position of each element.
	ways := make([]int, 401)
	ways[0] = 1
	for i := 1; i < n; i++ {
		next := make([]int, 401)
		for c := range next {
			for added := 0; added <= min(i, c); added++ {
				next[c] += ways[c-added]
			}
			next[c] %= mod
		}
		ways = next
	}
	equal(t, within(t, 50, func() int { return numberOfPermutations(n, [][]int{{n - 1, 400}}) }), ways[400])
	equal(t, numberOfPermutations(n, [][]int{{n - 1, 1}}), n-1)
	// With one new inversion per element, every prefix is pinned to a single choice.
	requirements := make([][]int, n)
	for i := range requirements {
		requirements[i] = []int{i, i}
	}
	equal(t, within(t, 50, func() int { return numberOfPermutations(n, requirements) }), 1)
}
