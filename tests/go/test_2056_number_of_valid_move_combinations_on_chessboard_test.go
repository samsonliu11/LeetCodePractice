package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countCombinations([]string{"rook"}, [][]int{{1, 1}}), 15)
	equal(t, countCombinations([]string{"queen"}, [][]int{{1, 1}}), 22)
	equal(t, countCombinations([]string{"bishop"}, [][]int{{4, 3}}), 12)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 60; round++ {
		pieces, positions := []string{}, [][]int{}
		cells := r.Perm(r.pick(4, 64))
		for i := range r.between(1, 3) {
			kind := r.Intn(3)
			if slices.Contains(pieces, "queen") {
				kind = r.Intn(2)
			}
			pieces = append(pieces, []string{"rook", "bishop", "queen"}[kind])
			positions = append(positions, []int{cells[i]/8 + 1, cells[i]%8 + 1})
		}
		// List full trajectories over eight seconds, then test all combinations.
		paths := make([][][8]int, len(pieces))
		for i, p := range positions {
			for cell := range 64 {
				dr, dc := cell/8+1-p[0], cell%8+1-p[1]
				size := max(dr, -dr, dc, -dc)
				straight, diagonal := dr == 0 || dc == 0, dr == dc || dr == -dc
				if size > 0 && !(straight && pieces[i] != "bishop" || diagonal && pieces[i] != "rook") {
					continue
				}
				var path [8]int
				for second := range path {
					at := min(second+1, size)
					if size > 0 {
						path[second] = (p[0]+dr/size*at)*10 + p[1] + dc/size*at
					} else {
						path[second] = p[0]*10 + p[1]
					}
				}
				paths[i] = append(paths[i], path)
			}
		}
		want := 0
		picked := make([][8]int, len(pieces))
		var combine func(i int)
		combine = func(i int) {
			if i == len(pieces) {
				for second := range 8 {
					used := map[int]bool{}
					for _, path := range picked {
						if used[path[second]] {
							return
						}
						used[path[second]] = true
					}
				}
				want++
				return
			}
			for _, path := range paths[i] {
				picked[i] = path
				combine(i + 1)
			}
		}
		combine(0)
		equal(t, countCombinations(pieces, positions), want, pieces, positions)
	}
}

func TestLarge(t *testing.T) {
	pieces := []string{"queen", "rook", "rook", "rook"}
	got := within(t, 200, func() int { return countCombinations(pieces, [][]int{{4, 4}, {1, 8}, {8, 1}, {6, 7}}) })
	ok(t, got > 50000 && got <= 28*15*15*15, got)
}
