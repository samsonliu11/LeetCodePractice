// Time: O(mn)
// Space: O(mn)
// Topic: Breadth-First Search, Matrix

func maximumMinutes(grid [][]int) int {
	const unreachable = 1_000_000_000
	rows, cols := len(grid), len(grid[0])
	spread := func(queue []int) []int {
		minutes := make([]int, rows*cols)
		for cell := range minutes {
			minutes[cell] = unreachable
		}
		for _, cell := range queue {
			minutes[cell] = 0
		}
		for head := 0; head < len(queue); head++ {
			r, c := queue[head]/cols, queue[head]%cols
			for _, d := range [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
				a, b := r+d[0], c+d[1]
				if a < 0 || a == rows || b < 0 || b == cols || grid[a][b] == 2 {
					continue
				}
				if next := a*cols + b; minutes[next] == unreachable {
					minutes[next] = minutes[queue[head]] + 1
					queue = append(queue, next)
				}
			}
		}
		return minutes
	}
	var flames []int
	for r, row := range grid {
		for c, x := range row {
			if x == 1 {
				flames = append(flames, r*cols+c)
			}
		}
	}
	fire, person := spread(flames), spread([]int{0})
	house := rows*cols - 1
	if person[house] == unreachable {
		return -1
	}
	if fire[house] == unreachable {
		return unreachable
	}
	// Arriving together with the fire is fine at the safehouse only, so the last delay works iff
	// the cell before is still ahead of the fire. Being ahead there implies it all along the path.
	spare := fire[house] - person[house]
	if spare < 0 {
		return -1
	}
	if max(fire[house-1]-person[house-1], fire[house-cols]-person[house-cols]) > spare {
		return spare
	}
	return spare - 1
}
