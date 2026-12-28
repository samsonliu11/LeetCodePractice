package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minCost(2, 2, [][]int{{5, 3}, {1, 4}}), int64(8))
	equal(t, minCost(2, 2, [][]int{{0, 7}, {3, 2}}), int64(7))
	equal(t, minCost(2, 3, [][]int{{8, 0, 9}, {7, 4, 1}}), int64(12))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		m, n := r.between(1, 4), r.between(1, 4)
		if m*n == 1 {
			continue
		}
		penalty := r.grid(m, n, 0, r.pick(0, 3, 20, 100))
		// Repeat all actions by number until no cost improves for two rounds.
		const far = math.MaxInt / 2
		cost, want := map[[2]int]int{{0, 0}: 1}, far
		for action, idle := 1, 0; idle < 2*m*n+2; action++ {
			next := map[[2]int]int{}
			idle++
			for at, spent := range cost {
				for _, move := range [][3]int{{0, 0, 0}, {0, 1, 1}, {1, 0, 1}, {0, -1, 2}, {-1, 0, 2}} {
					i, j := at[0]+move[0], at[1]+move[1]
					if i < 0 || j < 0 || i == m || j == n {
						continue
					}
					total := spent
					if move[2] > 0 {
						total += (i + 1) * (j + 1)
					}
					if move[2] == 0 || (move[2] == 1) != (action%2 == 1) {
						total += penalty[at[0]][at[1]]
					}
					if known, found := next[[2]int{i, j}]; total < want && (!found || total < known) {
						next[[2]int{i, j}] = total
					}
				}
			}
			cost = next
			if total, found := cost[[2]int{m - 1, n - 1}]; found && total < want {
				want, idle = total, 0
			}
		}
		equal(t, minCost(m, n, penalty), int64(want), penalty)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	wide := [][]int{make([]int, n)}
	// Without penalties every step just pays the entrance.
	equal(t, within(t, 150, func() int64 { return minCost(1, n, wide) }), int64(n)*int64(n+1)/2)
	r := newRandom()
	square := r.grid(316, 316, 0, 100000)
	within(t, 250, func() int64 { return minCost(316, 316, square) })
	for j := range wide[0] {
		wide[0][j] = 100000
	}
	// In a single row every second step has to pay.
	equal(t, within(t, 150, func() int64 { return minCost(1, n, wide) }), int64(n)*int64(n+1)/2+int64(n/2-1)*100000)
}
