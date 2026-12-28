// Time: O(mn)
// Space: O(mn)
// Topic: Matrix, Graph, Topological Sort

func longestIncreasingPath(matrix [][]int) int {
	rows, cols := len(matrix), len(matrix[0])
	larger := make([]int8, rows*cols)
	queue := make([]int, 0, rows*cols)
	directions := [4][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}
	for i := range larger {
		r, c := i/cols, i%cols
		for _, d := range directions {
			y, x := r+d[0], c+d[1]
			if y >= 0 && y < rows && x >= 0 && x < cols && matrix[y][x] > matrix[r][c] {
				larger[i]++
			}
		}
		if larger[i] == 0 {
			queue = append(queue, i)
		}
	}
	// Peel local maxima; the number of peeled layers is the longest path.
	length := 0
	for head := 0; head < len(queue); length++ {
		for end := len(queue); head < end; head++ {
			r, c := queue[head]/cols, queue[head]%cols
			for _, d := range directions {
				y, x := r+d[0], c+d[1]
				if y < 0 || y >= rows || x < 0 || x >= cols || matrix[y][x] >= matrix[r][c] {
					continue
				}
				if larger[y*cols+x]--; larger[y*cols+x] == 0 {
					queue = append(queue, y*cols+x)
				}
			}
		}
	}
	return length
}
