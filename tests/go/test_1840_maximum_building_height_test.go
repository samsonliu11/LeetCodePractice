package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxBuilding(5, [][]int{{2, 1}, {4, 1}}), 2)
	equal(t, maxBuilding(6, [][]int{}), 5)
	equal(t, maxBuilding(10, [][]int{{5, 3}, {2, 5}, {7, 4}, {10, 3}}), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(2, 9)
		var restrictions [][]int
		limit := make([]int, n+1)
		for id := range limit {
			limit[id] = n
		}
		limit[1] = 0
		for _, i := range r.Perm(n - 1)[:r.between(0, n-1)] {
			limit[i+2] = r.pick(r.between(0, 6), 1000000000)
			restrictions = append(restrictions, []int{i + 2, limit[i+2]})
		}
		// Follow all heights reachable from the left that can still be completed.
		alive := make([][]bool, n+2)
		for id := n + 1; id >= 1; id-- {
			alive[id] = make([]bool, n+2)
			for h := range n + 1 {
				alive[id][h] = id > n || h <= limit[id] &&
					(alive[id+1][h] || alive[id+1][h+1] || h > 0 && alive[id+1][h-1])
			}
		}
		reach, want := map[int]bool{0: true}, 0
		for id := 1; id <= n; id++ {
			next := map[int]bool{}
			for h := range reach {
				if alive[id][h] {
					want = max(want, h)
					next[h], next[h+1] = true, true
					if h > 0 {
						next[h-1] = true
					}
				}
			}
			reach = next
		}
		equal(t, maxBuilding(n, restrictions), want, n, restrictions)
	}
}

func TestLarge(t *testing.T) {
	n := 1000000000
	restrictions := make([][]int, 100000)
	for i := range restrictions {
		restrictions[i] = []int{n - i*10, 0}
	}
	equal(t, within(t, 150, func() int { return maxBuilding(n, restrictions) }), (n-999990-1)/2)
	equal(t, maxBuilding(n, nil), n-1)
	equal(t, maxBuilding(2, [][]int{{2, 0}}), 0)
}
