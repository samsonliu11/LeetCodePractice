package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, canMouseWin([]string{"####F", "#C...", "M...."}, 1, 2), true)
	equal(t, canMouseWin([]string{"M.C...F"}, 1, 4), true)
	equal(t, canMouseWin([]string{"M.C...F"}, 1, 3), false)
}

// simulate evaluates the game turn by turn, backwards from the 1000-turn limit.
func simulate(grid []string, catJump, mouseJump int) bool {
	rows, cols := len(grid), len(grid[0])
	cells := rows * cols
	find := func(ch string) int { return strings.Index(strings.Join(grid, ""), ch) }
	food := find("F")
	can := func(a, b, jump int) bool {
		y, x, v, u := a/cols, a%cols, b/cols, b%cols
		if y != v && x != u || max(y-v, v-y)+max(x-u, u-x) > jump {
			return false
		}
		for i := min(y, v); i <= max(y, v); i++ {
			for j := min(x, u); j <= max(x, u); j++ {
				if grid[i][j] == '#' {
					return false
				}
			}
		}
		return true
	}
	win := make([][]bool, cells)
	for m := range win {
		win[m] = make([]bool, cells)
	}
	for turn := 1000; turn >= 0; turn-- {
		next := make([][]bool, cells)
		same := true
		for m := range cells {
			next[m] = make([]bool, cells)
			for c := range cells {
				if m == c || c == food {
					continue
				}
				if m == food {
					next[m][c] = true
					continue
				}
				value := turn%2 == 1
				for to := range cells {
					if turn%2 == 0 && can(m, to, mouseJump) && win[to][c] {
						value = true
					}
					if turn%2 == 1 && can(c, to, catJump) && !win[m][to] {
						value = false
					}
				}
				next[m][c] = value
				same = same && value == win[m][c]
			}
		}
		win = next
		_ = same
	}
	return win[find("M")][find("C")]
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 60 {
		rows, cols := r.between(1, 3), r.between(3, 4)
		cells := []byte(r.text(rows*cols, "...#"))
		at := r.Perm(len(cells))
		cells[at[0]], cells[at[1]], cells[at[2]] = 'C', 'M', 'F'
		grid := make([]string, rows)
		for i := range grid {
			grid[i] = string(cells[i*cols : (i+1)*cols])
		}
		a, b := r.between(1, 3), r.between(1, 3)
		equal(t, canMouseWin(grid, a, b), simulate(grid, a, b), grid, a, b)
	}
}

func TestLarge(t *testing.T) {
	grid := []string{"M.......", "........", "........", "........", "........", "........", "........", ".......F"}
	grid[3] = "...C...."
	within(t, 200, func() bool { return canMouseWin(grid, 8, 8) })
	equal(t, canMouseWin([]string{"C.....MF"}, 8, 1), true)
	equal(t, canMouseWin([]string{"M......F", ".######.", "C......."}, 1, 8), true)
	equal(t, canMouseWin([]string{"M#F", ".#.", ".#C"}, 1, 8), false)
}
