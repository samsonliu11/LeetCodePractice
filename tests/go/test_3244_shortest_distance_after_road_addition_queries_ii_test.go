package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, shortestDistanceAfterQueries(5, [][]int{{2, 4}, {0, 2}, {0, 4}}), []int{3, 2, 1})
	equal(t, shortestDistanceAfterQueries(4, [][]int{{0, 3}, {0, 2}}), []int{1, 1})
}

// laminar draws distinct roads of length at least two that never cross.
func laminar(r random, n, attempts int) [][]int {
	var roads [][]int
	for range attempts {
		a, b := r.Intn(n), r.Intn(n)
		valid := a+1 < b
		for _, q := range roads {
			valid = valid && !(a == q[0] && b == q[1]) && !(a < q[0] && q[0] < b && b < q[1]) && !(q[0] < a && a < q[1] && q[1] < b)
		}
		if valid {
			roads = append(roads, []int{a, b})
		}
	}
	return roads
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(3, 12)
		queries := laminar(r, n, 40)
		if len(queries) == 0 {
			continue
		}
		want := make([]int, len(queries))
		for i := range queries {
			steps := make([]int, n)
			for v := 1; v < n; v++ {
				steps[v] = steps[v-1] + 1
				for _, q := range queries[:i+1] {
					if q[1] == v {
						steps[v] = min(steps[v], steps[q[0]]+1)
					}
				}
			}
			want[i] = steps[n-1]
		}
		equal(t, shortestDistanceAfterQueries(n, queries), want, n, queries)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	var grow, shrink, halves [][]int
	for v := 2; v < n; v++ {
		grow = append(grow, []int{0, v})
		shrink = append(shrink, []int{0, n + 1 - v})
	}
	for width := 2; width < n; width *= 2 {
		for v := 0; v+width < n; v += width {
			halves = append(halves, []int{v, v + width})
		}
	}
	for _, queries := range [][][]int{grow, shrink, halves} {
		got := within(t, 200, func() []int { return shortestDistanceAfterQueries(n, queries) })
		ok(t, got[len(got)-1] < 20)
	}
}
