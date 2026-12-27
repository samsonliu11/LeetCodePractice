package solution

import (
	"bytes"
	"maps"
	"slices"
	"strings"
	"testing"
)

func board(rows ...string) [][]byte {
	grid := make([][]byte, len(rows))
	for i, row := range rows {
		grid[i] = []byte(row)
	}
	return grid
}

func TestExamples(t *testing.T) {
	equal(t, minPushBox(board("######", "#T####", "#..B.#", "#.##.#", "#...S#", "######")), 3)
	equal(t, minPushBox(board("######", "#T####", "#..B.#", "####.#", "#...S#", "######")), -1)
	equal(t, minPushBox(board("######", "#T..##", "#.#B.#", "#....#", "#...S#", "######")), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[int]int{}
	for round := 0; round < 2500; round++ {
		rows, cols := r.between(1, 5), r.between(2, 5)
		if rows*cols < 3 {
			continue
		}
		grid := make([][]byte, rows)
		for i := range grid {
			grid[i] = []byte(r.text(cols, "...."+"#"))
		}
		cells := r.Perm(rows * cols)
		for i, c := range []byte("SBT") {
			grid[cells[i]/cols][cells[i]%cols] = c
		}
		// Relax the push counts of all player and box positions until nothing changes.
		type state struct{ x, y, a, b int }
		cost := map[state]int{{cells[0] / cols, cells[0] % cols, cells[1] / cols, cells[1] % cols}: 0}
		open := func(x, y int) bool { return x >= 0 && y >= 0 && x < rows && y < cols && grid[x][y] != '#' }
		pending := slices.Collect(maps.Keys(cost))
		for len(pending) > 0 {
			s := pending[0]
			pending = pending[1:]
			for _, d := range [][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}} {
				next, price := state{s.x + d[0], s.y + d[1], s.a, s.b}, cost[s]
				if next.x == s.a && next.y == s.b {
					next.a, next.b = s.a+d[0], s.b+d[1]
					price++
				}
				if !open(next.x, next.y) || !open(next.a, next.b) {
					continue
				}
				if old, known := cost[next]; !known || price < old {
					cost[next] = price
					pending = append(pending, next)
				}
			}
		}
		want := -1
		for s, price := range cost {
			if s.a == cells[2]/cols && s.b == cells[2]%cols && (want < 0 || price < want) {
				want = price
			}
		}
		seen[want]++
		equal(t, minPushBox(grid), want, rows, cols, string(bytes.Join(grid, []byte("/"))))
	}
	ok(t, seen[-1] > 100 && seen[1] > 100 && seen[3] > 20, seen)
}

func TestLarge(t *testing.T) {
	rows := make([]string, 20)
	for i := range rows {
		rows[i] = strings.Repeat(".", 20)
	}
	rows[0] = "S" + rows[0][1:]
	rows[1] = ".B" + rows[1][2:]
	rows[19] = rows[19][:19] + "T"
	equal(t, within(t, 200, func() int { return minPushBox(board(rows...)) }), 36)
}
