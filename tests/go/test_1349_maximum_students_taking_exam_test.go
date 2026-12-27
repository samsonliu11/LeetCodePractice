package solution

import (
	"math/bits"
	"testing"
)

func room(rows ...string) [][]byte {
	seats := make([][]byte, len(rows))
	for i, row := range rows {
		seats[i] = []byte(row)
	}
	return seats
}

func TestExamples(t *testing.T) {
	equal(t, maxStudents(room("#.##.#", ".####.", "#.##.#")), 4)
	equal(t, maxStudents(room(".#", "##", "#.", "##", ".#")), 3)
	equal(t, maxStudents(room("#...#", ".#.#.", "..#..", ".#.#.", "#...#")), 10)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 400; round++ {
		rows, cols := r.between(1, 4), r.between(1, 4)
		lines := make([]string, rows)
		for i := range lines {
			lines[i] = r.text(cols, "...#")
		}
		want := 0
		for mask := range 1 << (rows * cols) {
			valid := true
			taken := func(i, j int) bool { return j >= 0 && j < cols && mask>>(i*cols+j)&1 == 1 }
			for cell := range rows * cols {
				i, j := cell/cols, cell%cols
				if taken(i, j) {
					valid = valid && lines[i][j] == '.' && !taken(i, j+1)
					valid = valid && (i == 0 || !taken(i-1, j-1) && !taken(i-1, j+1))
				}
			}
			if valid {
				want = max(want, bits.OnesCount(uint(mask)))
			}
		}
		equal(t, maxStudents(room(lines...)), want, lines)
	}
}

func TestLarge(t *testing.T) {
	full := make([]string, 8)
	for i := range full {
		full[i] = "........"
	}
	equal(t, within(t, 20, func() int { return maxStudents(room(full...)) }), 32)
}
