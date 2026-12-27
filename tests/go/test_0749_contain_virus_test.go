package solution

import (
	"maps"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, containVirus([][]int{{0, 1, 0, 0, 0, 0, 0, 1}, {0, 1, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 0}}), 10)
	equal(t, containVirus([][]int{{1, 1, 1}, {1, 0, 1}, {1, 1, 1}}), 4)
	equal(t, containVirus([][]int{{1, 1, 1, 0, 0, 0, 0, 0, 0}, {1, 0, 1, 0, 1, 1, 1, 1, 1}, {1, 1, 1, 0, 0, 0, 0, 0, 0}}), 13)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	checked := 0
	for round := 0; round < 4000; round++ {
		rows, cols := r.between(1, 6), r.between(1, 6)
		grid := r.grid(rows, cols, 0, 0)
		sick := map[[2]int]bool{}
		for i := range rows {
			for j := range cols {
				if r.Intn(4) == 0 {
					grid[i][j] = 1
					sick[[2]int{i, j}] = true
				}
			}
		}
		// Model walls as explicit edges between cells.
		walls, tie := map[[4]int]bool{}, false
		neighbors := func(cell [2]int) [][2]int {
			var open [][2]int
			for _, d := range [][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}} {
				a, b := cell[0]+d[0], cell[1]+d[1]
				if a >= 0 && b >= 0 && a < rows && b < cols && !walls[[4]int{cell[0], cell[1], a, b}] {
					open = append(open, [2]int{a, b})
				}
			}
			return open
		}
		want := 0
		for {
			done, most := map[[2]int]bool{}, 0
			var chosen map[[2]int]bool
			for start := range sick {
				if done[start] {
					continue
				}
				component, threat := map[[2]int]bool{start: true}, map[[2]int]bool{}
				stack := [][2]int{start}
				for len(stack) > 0 {
					cell := stack[len(stack)-1]
					stack = stack[:len(stack)-1]
					done[cell] = true
					for _, next := range neighbors(cell) {
						if !sick[next] {
							threat[next] = true
						} else if !component[next] {
							component[next] = true
							stack = append(stack, next)
						}
					}
				}
				if len(threat) == most && most > 0 {
					tie = true
				}
				if len(threat) > most {
					most, chosen = len(threat), component
				}
			}
			if most == 0 || tie {
				break
			}
			for cell := range chosen {
				for _, next := range neighbors(cell) {
					if !sick[next] {
						want++
						walls[[4]int{cell[0], cell[1], next[0], next[1]}] = true
						walls[[4]int{next[0], next[1], cell[0], cell[1]}] = true
					}
				}
			}
			spread := map[[2]int]bool{}
			for cell := range sick {
				for _, next := range neighbors(cell) {
					spread[next] = true
				}
			}
			maps.Copy(sick, spread)
		}
		if !tie {
			checked++
			equal(t, containVirus(grid), want, grid)
		}
	}
	ok(t, checked > 1000, checked)
}

func TestLarge(t *testing.T) {
	grid := newRandom().grid(50, 50, 0, 0)
	equal(t, containVirus(grid), 0)
	grid[25][25] = 1
	equal(t, containVirus(grid), 4)
	for i := range 50 {
		for j := range 50 {
			if (i*7+j*3)%11 == 0 {
				grid[i][j] = 1
			}
		}
	}
	within(t, 200, func() int { return containVirus(grid) })
	equal(t, containVirus(newRandom().grid(50, 50, 1, 1)), 0)
}
