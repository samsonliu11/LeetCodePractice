package solution

import "testing"

func check(t *testing.T, pairs [][]int) {
	t.Helper()
	got := validArrangement(pairs)
	for i := 1; i < len(got); i++ {
		ok(t, got[i-1][1] == got[i][0], "broken chain", pairs, got)
	}
	left := map[[2]int]int{}
	for _, p := range pairs {
		left[[2]int{p[0], p[1]}]++
	}
	equal(t, len(got), len(pairs))
	for _, p := range got {
		left[[2]int{p[0], p[1]}]--
	}
	for _, count := range left {
		ok(t, count == 0, "not a rearrangement", pairs, got)
	}
}

func TestExamples(t *testing.T) {
	check(t, [][]int{{5, 1}, {4, 5}, {11, 9}, {9, 4}})
	check(t, [][]int{{1, 3}, {3, 2}, {2, 1}})
	check(t, [][]int{{1, 2}, {1, 3}, {2, 1}})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		n := r.between(2, 7)
		used, at := map[[2]int]bool{}, r.Intn(n)
		var pairs [][]int
		// A random trail always admits a valid arrangement.
		for range r.between(1, 25) {
			to := r.Intn(n)
			if to != at && !used[[2]int{at, to}] {
				used[[2]int{at, to}] = true
				pairs = append(pairs, []int{at * 166666666, to * 166666666})
				at = to
			}
		}
		if len(pairs) == 0 {
			continue
		}
		r.Shuffle(len(pairs), func(i, j int) { pairs[i], pairs[j] = pairs[j], pairs[i] })
		check(t, pairs)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	chain, stars := make([][]int, 100000), make([][]int, 100000)
	for i, v := range r.Perm(100000) {
		chain[i] = []int{v, v + 1}
		// Every other edge returns to the hub.
		if v%2 == 0 {
			stars[i] = []int{0, v/2 + 1}
		} else {
			stars[i] = []int{v/2 + 1, 0}
		}
	}
	within(t, 600, func() int { check(t, chain); return 0 })
	within(t, 600, func() int { check(t, stars); return 0 })
}
