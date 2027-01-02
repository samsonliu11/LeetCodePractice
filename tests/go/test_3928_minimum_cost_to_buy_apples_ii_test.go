package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minCost(2, []int{8, 3}, [][]int{{0, 1, 1, 2}}), []int{6, 3})
	equal(t, minCost(3, []int{9, 4, 6}, [][]int{{0, 1, 1, 3}, {1, 2, 4, 2}}), []int{8, 4, 6})
	equal(t, minCost(3, []int{10, 11, 1}, [][]int{{0, 2, 1, 3}, {1, 2, 3, 4}, {0, 1, 5, 2}}), []int{5, 11, 1})
	equal(t, minCost(1, []int{7}, nil), []int{7})
}

// closure returns all pairwise shortest distances for one weight per road.
func closure(n int, roads [][]int, weight func(road []int) int) [][]int {
	result := make([][]int, n)
	for a := range result {
		result[a] = make([]int, n)
		for b := range result[a] {
			if a != b {
				result[a][b] = 1 << 50
			}
		}
	}
	for _, r := range roads {
		result[r[0]][r[1]] = weight(r)
		result[r[1]][r[0]] = weight(r)
	}
	for k := range n {
		for _, row := range result {
			for b, onward := range result[k] {
				row[b] = min(row[b], row[k]+onward)
			}
		}
	}
	return result
}

func reference(n int, prices []int, roads [][]int) []int {
	empty := closure(n, roads, func(r []int) int { return r[2] })
	loaded := closure(n, roads, func(r []int) int { return r[2] * r[3] })
	want := make([]int, n)
	for i := range want {
		want[i] = prices[i]
		for j := range n {
			want[i] = min(want[i], empty[i][j]+prices[j]+loaded[j][i])
		}
	}
	return want
}

func build(r random, n, tries, cost, tax int) [][]int {
	used := map[[2]int]bool{}
	var roads [][]int
	for range tries {
		u, v := r.Intn(n), r.Intn(n)
		if u == v || used[[2]int{u, v}] || used[[2]int{v, u}] {
			continue
		}
		used[[2]int{u, v}] = true
		roads = append(roads, []int{u, v, r.between(1, cost), r.between(1, tax)})
	}
	return roads
}

func TestRandom(t *testing.T) {
	r := newRandom()
	moved := 0
	for range 4000 {
		n := r.between(1, 9)
		roads := build(r, n, r.between(0, 25), r.pick(3, 20, 1000000000), r.pick(1, 5, 100))
		prices := r.ints(n, 1, r.pick(10, 300, 1000000000))
		want := reference(n, prices, roads)
		for i := range want {
			if want[i] < prices[i] {
				moved++
			}
		}
		equal(t, minCost(n, prices, roads), want, prices, roads)
	}
	ok(t, moved > 1000, moved)
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 1000
	// One cheap shop far below the others keeps every search wide open.
	prices := r.ints(n, 1000000000, 1000000000)
	prices[0] = 1
	roads := build(r, n, 2003, 1000, 100)
	ok(t, len(roads) > 1900 && len(roads) <= 2000, len(roads))
	got := within(t, 1500, func() []int { return minCost(n, prices, roads) })
	equal(t, got, reference(n, prices, roads))
	// Cheap return trips on a long path.
	chain := line(n)
	for i := range chain {
		chain[i] = append(chain[i], 1, 1)
	}
	got = within(t, 1500, func() []int { return minCost(n, prices, chain) })
	for i, cost := range got {
		equal(t, cost, 2*i+1)
	}
}
