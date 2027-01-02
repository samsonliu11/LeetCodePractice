package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maximalPathQuality([]int{0, 32, 10, 43}, [][]int{{0, 1, 10}, {1, 2, 15}, {0, 3, 10}}, 49), 75)
	equal(t, maximalPathQuality([]int{5, 10, 15, 20}, [][]int{{0, 1, 10}, {1, 2, 10}, {0, 3, 10}}, 30), 25)
	equal(t, maximalPathQuality([]int{1, 2, 3, 4}, [][]int{{0, 1, 10}, {1, 2, 11}, {2, 3, 12}, {1, 3, 13}}, 50), 7)
	equal(t, maximalPathQuality([]int{7}, nil, 10), 7)
	equal(t, maximalPathQuality([]int{0, 5}, [][]int{{0, 1, 50}}, 100), 5)
	equal(t, maximalPathQuality([]int{0, 5}, [][]int{{0, 1, 50}}, 99), 0)
}

// reference tabulates, second by second, which (node, visited set) pairs are reachable.
func reference(values []int, edges [][]int, maxTime int) int {
	n := len(values)
	reachable := make([][]bool, maxTime+1)
	for i := range reachable {
		reachable[i] = make([]bool, n<<n)
	}
	reachable[0][1] = true
	best := 0
	for now, states := range reachable {
		for state, present := range states {
			if !present {
				continue
			}
			v, set := state>>n, state&(1<<n-1)
			if v == 0 {
				quality := 0
				for i, x := range values {
					quality += set >> i & 1 * x
				}
				best = max(best, quality)
			}
			for _, e := range edges {
				for side := range 2 {
					if e[side] == v && now+e[2] <= maxTime {
						u := e[1-side]
						reachable[now+e[2]][u<<n|set|1<<u] = true
					}
				}
			}
		}
	}
	return best
}

// sparse returns random edges with at most four per node.
func sparse(r random, n, tries, low, high int) [][]int {
	degree := make([]int, n)
	used := map[[2]int]bool{}
	var edges [][]int
	for range tries {
		u, v := r.Intn(n), r.Intn(n)
		if u >= v || used[[2]int{u, v}] || degree[u] == 4 || degree[v] == 4 {
			continue
		}
		used[[2]int{u, v}] = true
		degree[u]++
		degree[v]++
		edges = append(edges, []int{u, v, r.between(low, high)})
	}
	return edges
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 500 {
		n := r.between(1, 7)
		values := r.ints(n, 0, r.pick(3, 100000000))
		edges := sparse(r, n, r.between(0, 40), 10, r.pick(10, 15, 40))
		maxTime := r.between(10, 100)
		equal(t, maximalPathQuality(values, edges, maxTime), reference(values, edges, maxTime), values, edges, maxTime)
	}
}

func TestLarge(t *testing.T) {
	// Five nodes that are all adjacent give the most walks: four choices at every step.
	var complete [][]int
	for u := range 5 {
		for v := u + 1; v < 5; v++ {
			complete = append(complete, []int{u, v, 10})
		}
	}
	values := []int{100000000, 100000000, 100000000, 100000000, 100000000}
	equal(t, within(t, 400, func() int { return maximalPathQuality(values, complete, 100) }), 500000000)
	r := newRandom()
	for range 5 {
		edges := sparse(r, 1000, 200000, 10, 10)
		ok(t, len(edges) > 1900, len(edges))
		within(t, 400, func() int { return maximalPathQuality(r.ints(1000, 0, 100000000), edges, 100) })
	}
}
