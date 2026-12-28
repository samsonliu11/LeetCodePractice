package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numberOfSets(3, 5, [][]int{{0, 1, 2}, {1, 2, 10}, {0, 2, 10}}), 5)
	equal(t, numberOfSets(3, 5, [][]int{{0, 1, 20}, {0, 1, 10}, {1, 2, 2}, {0, 2, 2}}), 7)
	equal(t, numberOfSets(1, 10, [][]int{}), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 300 {
		n := r.between(1, 5)
		roads := r.tree(n)
		for range r.Intn(6) {
			if pair := r.Perm(n); n > 1 {
				roads = append(roads, pair[:2])
			}
		}
		for i := range roads {
			roads[i] = append(slices.Clone(roads[i]), r.between(1, 9))
		}
		limit, want := r.between(1, 20), 0
		for open := range 1 << n {
			valid := true
			for from := range n {
				// Walk every simple path between open branches.
				near := map[int]bool{}
				var walk func(at, seen, length int)
				walk = func(at, seen, length int) {
					if length > limit {
						return
					}
					near[at] = true
					for _, road := range roads {
						for side := range 2 {
							if to := road[1-side]; road[side] == at && open>>to&1 == 1 && seen>>to&1 == 0 {
								walk(to, seen|1<<to, length+road[2])
							}
						}
					}
				}
				if open>>from&1 == 1 {
					walk(from, 1<<from, 0)
					for to := range n {
						valid = valid && (open>>to&1 == 0 || near[to])
					}
				}
			}
			if valid {
				want++
			}
		}
		equal(t, numberOfSets(n, limit, roads), want, n, limit, roads)
	}
}

func TestLarge(t *testing.T) {
	var roads [][]int
	for i := range 1000 {
		a := i % 10
		b := (a + 1 + i/10%9) % 10
		roads = append(roads, []int{a, b, 1000})
	}
	equal(t, within(t, 50, func() int { return numberOfSets(10, 1000, roads) }), 1024)
	equal(t, within(t, 50, func() int { return numberOfSets(10, 999, roads) }), 11)
}
