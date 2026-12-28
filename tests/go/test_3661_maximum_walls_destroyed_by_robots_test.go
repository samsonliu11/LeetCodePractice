package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxWalls([]int{4}, []int{3}, []int{1, 10}), 1)
	equal(t, maxWalls([]int{10, 2}, []int{5, 1}, []int{5, 2, 7}), 3)
	equal(t, maxWalls([]int{1, 2}, []int{100, 1}, []int{10}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		limit := r.pick(10, 25)
		robots := r.Perm(limit)[:r.between(1, 6)]
		walls := r.Perm(limit)[:r.between(1, 9)]
		distance := r.ints(len(robots), 1, r.pick(3, 20))
		want := 0
		for mask := range 1 << len(robots) {
			hit := map[int]bool{}
			for i, at := range robots {
				step := 2*(mask>>i&1) - 1
				for moved := 0; moved <= distance[i]; moved++ {
					place := at + step*moved
					if moved > 0 && slices.Contains(robots, place) {
						break
					}
					if slices.Contains(walls, place) {
						hit[place] = true
					}
				}
			}
			want = max(want, len(hit))
		}
		equal(t, maxWalls(robots, distance, walls), want, robots, distance, walls)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	robots, distance, walls := make([]int, n), make([]int, n), make([]int, n)
	for i := range robots {
		robots[i], distance[i], walls[i] = 1000000000-10000*i, 100000, 1000000000-10000*i-1
	}
	// Everybody fires left.
	equal(t, within(t, 150, func() int { return maxWalls(robots, distance, walls) }), n)
	equal(t, within(t, 150, func() int { return maxWalls(robots, distance, robots) }), n)
	equal(t, maxWalls([]int{1}, []int{1}, []int{1000000000}), 0)
}
