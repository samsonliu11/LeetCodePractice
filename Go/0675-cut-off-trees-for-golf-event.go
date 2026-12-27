// Time: O((mn)^2)
// Space: O(mn)
// Topic: Breadth-First Search, Sorting, Matrix

import "slices"

func cutOffTree(forest [][]int) int {
	rows, cols := len(forest), len(forest[0])
	height := func(cell int) int { return forest[cell/cols][cell%cols] }
	var trees []int
	for cell := range rows * cols {
		if height(cell) > 1 {
			trees = append(trees, cell)
		}
	}
	slices.SortFunc(trees, func(a, b int) int { return height(a) - height(b) })

	steps := make([]int, rows*cols)
	queue := make([]int, 0, rows*cols)
	walk := func(from, to int) int {
		for cell := range steps {
			steps[cell] = -1
		}
		steps[from] = 0
		queue = append(queue[:0], from)
		for head := 0; head < len(queue) && steps[to] < 0; head++ {
			cell := queue[head]
			r, c := cell/cols, cell%cols
			for _, d := range [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
				a, b := r+d[0], c+d[1]
				if a >= 0 && a < rows && b >= 0 && b < cols && forest[a][b] > 0 && steps[a*cols+b] < 0 {
					steps[a*cols+b] = steps[cell] + 1
					queue = append(queue, a*cols+b)
				}
			}
		}
		return steps[to]
	}
	total, position := 0, 0
	for _, tree := range trees {
		distance := walk(position, tree)
		if distance < 0 {
			return -1
		}
		total += distance
		position = tree
	}
	return total
}
