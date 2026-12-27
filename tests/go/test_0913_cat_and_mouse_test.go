package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, catMouseGame([][]int{{2, 5}, {3}, {0, 4, 5}, {1, 4, 5}, {2, 3}, {0, 2, 3}}), 0)
	equal(t, catMouseGame([][]int{{1, 3}, {0}, {3}, {0, 2}}), 1)
}

// bounded plays minimax to a depth that exceeds the number of distinct positions.
func bounded(graph [][]int) int {
	n := len(graph)
	outcome := func(m, c int) int {
		if m == 0 {
			return 1
		}
		if m == c {
			return 2
		}
		return 0
	}
	current := map[[3]int]int{}
	for depth := 0; depth <= 2*n*n; depth++ {
		next := map[[3]int]int{}
		for m := 0; m < n; m++ {
			for c := 1; c < n; c++ {
				for turn := 0; turn < 2; turn++ {
					key := [3]int{m, c, turn}
					if next[key] = outcome(m, c); next[key] != 0 || depth == 0 {
						continue
					}
					seen := [3]bool{}
					if turn == 0 {
						for _, v := range graph[m] {
							seen[current[[3]int{v, c, 1}]] = true
						}
					} else {
						for _, v := range graph[c] {
							if v != 0 {
								seen[current[[3]int{m, v, 0}]] = true
							}
						}
					}
					own, other := turn+1, 2-turn
					switch {
					case seen[own]:
						next[key] = own
					case !seen[0]:
						next[key] = other
					}
				}
			}
		}
		current = next
	}
	return current[[3]int{1, 2, 0}]
}

func randomGame(r random, n, density int) [][]int {
	for {
		graph := make([][]int, n)
		for a := 0; a < n; a++ {
			for b := a + 1; b < n; b++ {
				if r.Intn(100) < density {
					graph[a] = append(graph[a], b)
					graph[b] = append(graph[b], a)
				}
			}
		}
		valid := len(graph[0]) > 0
		for v := 1; v < n; v++ {
			valid = valid && len(graph[v]) > 0 && graph[v][len(graph[v])-1] != 0
		}
		if valid {
			return graph
		}
	}
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[int]int{}
	for round := 0; round < 400; round++ {
		graph := randomGame(r, r.between(3, 7), r.between(35, 80))
		want := bounded(graph)
		seen[want]++
		equal(t, catMouseGame(graph), want, graph)
	}
	ok(t, len(seen) == 3, seen)
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, density := range []int{8, 50, 100} {
		graph := randomGame(r, 50, density)
		within(t, 1000, func() int { return catMouseGame(graph) })
	}
}
