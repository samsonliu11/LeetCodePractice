package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxScore(4, [][]int{{0, 1}, {1, 2}, {2, 3}}), 23)
	equal(t, maxScore(6, [][]int{{0, 3}, {4, 5}, {2, 0}, {1, 3}, {2, 4}, {1, 5}}), 82)
	equal(t, maxScore(2, [][]int{{1, 0}}), 2)
	equal(t, maxScore(3, [][]int{{0, 1}, {1, 2}, {2, 0}}), 11)
}

// connect joins nodes along label, and its ends too when the graph is a cycle.
func connect(label []int, cycle bool) [][]int {
	n := len(label)
	var edges [][]int
	for i := 1; i < n; i++ {
		edges = append(edges, []int{label[i-1], label[i]})
	}
	if cycle {
		edges = append(edges, []int{label[n-1], label[0]})
	}
	return edges
}

func TestExhaustive(t *testing.T) {
	r := newRandom()
	for n := 2; n <= 8; n++ {
		for _, cycle := range []bool{false, true} {
			if cycle && n == 2 {
				continue
			}
			edges := connect(r.Perm(n), cycle)
			values := make([]int, n)
			for i := range values {
				values[i] = i + 1
			}
			want := 0
			permute(values, func(assigned []int) {
				score := 0
				for _, e := range edges {
					score += assigned[e[0]] * assigned[e[1]]
				}
				want = max(want, score)
			})
			equal(t, maxScore(n, edges), int64(want), n, edges)
		}
	}
}

// greedy places n, n-1, ... alternately at the two ends of a growing path.
func greedy(n int, cycle bool) int64 {
	left, right, score := n, n, 0
	for value := n - 1; value > 0; value-- {
		if left < right {
			left, right = right, left
		}
		score += left * value
		left = value
	}
	if cycle {
		score += left * right
	}
	return int64(score)
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, n := range []int{9, 100, 1001, 49999, 50000} {
		for _, cycle := range []bool{false, true} {
			edges := connect(r.Perm(n), cycle)
			equal(t, maxScore(n, edges), greedy(n, cycle), n, cycle)
		}
	}
}
