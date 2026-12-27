// Time: O(n^2)
// Space: O(n^2)
// Topic: Union Find, Matrix, Graph

import "slices"

func largestIsland(grid [][]int) int {
	n := len(grid)
	parent, size := make([]int, n*n), make([]int, n*n)
	for cell := range parent {
		parent[cell], size[cell] = cell, 1
	}
	root := func(cell int) int {
		for parent[cell] != cell {
			parent[cell] = parent[parent[cell]]
			cell = parent[cell]
		}
		return cell
	}
	join := func(a, b int) {
		if a, b = root(a), root(b); a != b {
			if size[a] < size[b] {
				a, b = b, a
			}
			parent[b] = a
			size[a] += size[b]
		}
	}
	for r, row := range grid {
		for c, land := range row {
			if land == 1 && r > 0 && grid[r-1][c] == 1 {
				join(r*n+c, r*n+c-n)
			}
			if land == 1 && c > 0 && row[c-1] == 1 {
				join(r*n+c, r*n+c-1)
			}
		}
	}
	best := 0
	for r, row := range grid {
		for c, land := range row {
			if land == 1 {
				best = max(best, size[root(r*n+c)])
				continue
			}
			total := 1
			var used [4]int
			for i, d := range [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
				a, b := r+d[0], c+d[1]
				if a < 0 || a == n || b < 0 || b == n || grid[a][b] == 0 {
					continue
				}
				// Roots are stored plus one so that 0 stays free.
				island := root(a*n+b) + 1
				if !slices.Contains(used[:i], island) {
					used[i] = island
					total += size[island-1]
				}
			}
			best = max(best, total)
		}
	}
	return best
}
