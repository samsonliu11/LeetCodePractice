// Time: O((m + n) * mn)
// Space: O(mn)
// Topic: Simulation, Depth-First Search, Matrix

func containVirus(isInfected [][]int) int {
	const infected, quarantined = 1, 2
	rows, cols := len(isInfected), len(isInfected[0])
	world := make([]int, 0, rows*cols)
	for _, row := range isInfected {
		world = append(world, row...)
	}
	type region struct {
		cells, threatened []int
		walls             int
	}
	total := 0
	for {
		var regions []region
		visited := make([]bool, len(world))
		// marked holds the last region that threatens a cell.
		marked := make([]int, len(world))
		worst := 0
		for start, state := range world {
			if state != infected || visited[start] {
				continue
			}
			visited[start] = true
			current := region{cells: []int{start}}
			for i := 0; i < len(current.cells); i++ {
				r, c := current.cells[i]/cols, current.cells[i]%cols
				for _, d := range [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
					a, b := r+d[0], c+d[1]
					if a < 0 || a == rows || b < 0 || b == cols {
						continue
					}
					next := a*cols + b
					switch {
					case world[next] == infected && !visited[next]:
						visited[next] = true
						current.cells = append(current.cells, next)
					case world[next] == 0:
						current.walls++
						if marked[next] != len(regions)+1 {
							marked[next] = len(regions) + 1
							current.threatened = append(current.threatened, next)
						}
					}
				}
			}
			regions = append(regions, current)
			if len(current.threatened) > len(regions[worst].threatened) {
				worst = len(regions) - 1
			}
		}
		if len(regions) == 0 || len(regions[worst].threatened) == 0 {
			return total
		}
		total += regions[worst].walls
		for i, current := range regions {
			if i == worst {
				for _, cell := range current.cells {
					world[cell] = quarantined
				}
				continue
			}
			for _, cell := range current.threatened {
				world[cell] = infected
			}
		}
	}
}
