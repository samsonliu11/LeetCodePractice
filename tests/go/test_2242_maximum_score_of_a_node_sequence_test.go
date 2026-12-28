package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maximumScore([]int{5, 2, 9, 8, 4}, [][]int{{0, 1}, {1, 2}, {2, 3}, {0, 2}, {1, 3}, {2, 4}}), 24)
	equal(t, maximumScore([]int{9, 20, 6, 4, 11, 12}, [][]int{{0, 3}, {5, 3}, {2, 4}, {1, 3}}), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(4, 8)
		scores := r.ints(n, 1, r.pick(3, 100, 100000000))
		var edges [][]int
		linked := make([][]bool, n)
		for a := range linked {
			linked[a] = make([]bool, n)
		}
		density := r.between(0, 4)
		for a := range n {
			for b := range a {
				if r.Intn(5) < density {
					edges = append(edges, []int{a, b})
					linked[a][b], linked[b][a] = true, true
				}
			}
		}
		want := -1
		for code := range n * n * n * n {
			a, b, c, d := code%n, code/n%n, code/n/n%n, code/n/n/n
			if a != c && a != d && b != d && linked[a][b] && linked[b][c] && linked[c][d] {
				want = max(want, scores[a]+scores[b]+scores[c]+scores[d])
			}
		}
		equal(t, maximumScore(scores, edges), want, scores, edges)
	}
}

func TestLarge(t *testing.T) {
	n := 50000
	scores := make([]int, n)
	for i := range scores {
		scores[i] = 100000000 - i
	}
	hub := star(n)
	equal(t, within(t, 100, func() int { return maximumScore(scores, hub) }), -1)
	equal(t, within(t, 100, func() int { return maximumScore(scores, line(n)) }), 400000000-6)
	equal(t, maximumScore(scores, nil), -1)
}
