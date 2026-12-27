package solution

import "testing"

func TestExamples(t *testing.T) {
	near(t, frogPosition(7, [][]int{{1, 2}, {1, 3}, {1, 7}, {2, 4}, {2, 6}, {3, 5}}, 2, 4), 0.16666666666666666, 1e-5)
	near(t, frogPosition(7, [][]int{{1, 2}, {1, 3}, {1, 7}, {2, 4}, {2, 6}, {3, 5}}, 1, 7), 0.3333333333333333, 1e-5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n, time := r.between(1, 8), r.between(1, 7)
		edges := shift(r.tree(n), 1)
		type state struct{ at, visited int }
		chances := map[state]float64{{1, 2}: 1}
		for range time {
			next := map[state]float64{}
			for s, p := range chances {
				var options []int
				for _, e := range edges {
					if e[0] == s.at && s.visited>>e[1]&1 == 0 {
						options = append(options, e[1])
					} else if e[1] == s.at && s.visited>>e[0]&1 == 0 {
						options = append(options, e[0])
					}
				}
				for _, u := range options {
					next[state{u, s.visited | 1<<u}] += p / float64(len(options))
				}
				if options == nil {
					next[s] += p
				}
			}
			chances = next
		}
		for target := 1; target <= n; target++ {
			want := 0.0
			for s, p := range chances {
				if s.at == target {
					want += p
				}
			}
			near(t, frogPosition(n, edges, time, target), want, 1e-9, n, edges, time, target)
		}
	}
}

func TestBounds(t *testing.T) {
	near(t, frogPosition(100, shift(line(100), 1), 50, 51), 1, 1e-9)
	near(t, frogPosition(100, shift(line(100), 1), 50, 100), 0, 0)
	near(t, frogPosition(100, shift(star(100), 1), 50, 100), 1.0/99, 1e-9)
	near(t, frogPosition(1, nil, 1, 1), 1, 0)
}
