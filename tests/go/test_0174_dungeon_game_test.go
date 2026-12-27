package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, calculateMinimumHP([][]int{{-2, -3, 3}, {-5, -10, 1}, {10, 30, -5}}), 7)
	equal(t, calculateMinimumHP([][]int{{0}}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		dungeon := r.grid(r.between(1, 5), r.between(1, 5), -r.pick(3, 1000), 5)
		want := 1 << 60
		var walk func(x, y, health, lowest int)
		walk = func(x, y, health, lowest int) {
			if x == len(dungeon) || y == len(dungeon[0]) {
				return
			}
			health += dungeon[x][y]
			lowest = min(lowest, health)
			if x == len(dungeon)-1 && y == len(dungeon[0])-1 {
				want = min(want, max(1, 1-lowest))
			}
			walk(x+1, y, health, lowest)
			walk(x, y+1, health, lowest)
		}
		walk(0, 0, 0, 0)
		equal(t, calculateMinimumHP(dungeon), want, dungeon)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, calculateMinimumHP(r.grid(200, 200, -1000, -1000)), 399001)
	equal(t, calculateMinimumHP(r.grid(200, 200, 1000, 1000)), 1)
}
