package solution

import (
	"maps"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxMoves(1, 1, [][]int{{0, 0}}), 4)
	equal(t, maxMoves(0, 2, [][]int{{1, 1}, {2, 2}, {3, 3}}), 8)
	equal(t, maxMoves(0, 0, [][]int{{1, 2}, {2, 4}}), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 80; round++ {
		area := r.pick(4, 50)
		used := map[[2]int]bool{}
		for len(used) < r.between(2, 6) {
			used[[2]int{r.Intn(area), r.Intn(area)}] = true
		}
		cells := slices.Collect(maps.Keys(used))
		slices.SortFunc(cells, func(a, b [2]int) int { return (a[0]-b[0])*50 + a[1] - b[1] })
		// Relax knight distances until nothing changes.
		between := func(from, to [2]int) int {
			level, seen := map[[2]int]bool{from: true}, map[[2]int]bool{from: true}
			for steps := 0; ; steps++ {
				if level[to] {
					return steps
				}
				next := map[[2]int]bool{}
				for cell := range level {
					for dx := -2; dx <= 2; dx++ {
						for dy := -2; dy <= 2; dy++ {
							target := [2]int{cell[0] + dx, cell[1] + dy}
							if dx*dx+dy*dy == 5 && min(target[0], target[1]) >= 0 && max(target[0], target[1]) < 50 && !seen[target] {
								seen[target], next[target] = true, true
							}
						}
					}
				}
				level = next
			}
		}
		table := make([][]int, len(cells))
		for i := range cells {
			for j := range cells {
				table[i] = append(table[i], between(cells[i], cells[j]))
			}
		}
		var play func(at int, left []int, alice bool) int
		play = func(at int, left []int, alice bool) int {
			var results []int
			for i, pawn := range left {
				rest := append(slices.Clone(left[:i]), left[i+1:]...)
				results = append(results, table[at][pawn]+play(pawn, rest, !alice))
			}
			switch {
			case len(results) == 0:
				return 0
			case alice:
				return slices.Max(results)
			default:
				return slices.Min(results)
			}
		}
		var left []int
		var positions [][]int
		for i, cell := range cells[1:] {
			left = append(left, i+1)
			positions = append(positions, []int{cell[0], cell[1]})
		}
		equal(t, maxMoves(cells[0][0], cells[0][1], positions), play(0, left, true), cells)
	}
}

func TestLarge(t *testing.T) {
	var positions [][]int
	for i := range 15 {
		positions = append(positions, []int{i * 3, 49 - i*2})
	}
	ok(t, within(t, 500, func() int { return maxMoves(0, 0, positions) }) >= 15)
}
