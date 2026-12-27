package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, cutOffTree([][]int{{1, 2, 3}, {0, 0, 4}, {7, 6, 5}}), 6)
	equal(t, cutOffTree([][]int{{1, 2, 3}, {0, 0, 0}, {7, 6, 5}}), -1)
	equal(t, cutOffTree([][]int{{2, 3, 4}, {0, 0, 5}, {8, 7, 6}}), 6)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[bool]int{}
	for round := 0; round < 1000; round++ {
		rows, cols := r.between(1, 5), r.between(1, 5)
		forest, heights := r.grid(rows, cols, 0, 0), r.Perm(rows*cols)
		var trees [][2]int
		for i := range rows {
			for j := range cols {
				if forest[i][j] = r.pick(0, 1, 1, 2); forest[i][j] == 2 {
					forest[i][j] += heights[i*cols+j]
					trees = append(trees, [2]int{i, j})
				}
			}
		}
		if len(trees) == 0 {
			continue
		}
		slices.SortFunc(trees, func(a, b [2]int) int { return forest[a[0]][a[1]] - forest[b[0]][b[1]] })
		// Relax all distances until they are stable.
		want, at := 0, [2]int{}
		for _, tree := range trees {
			distance := r.grid(rows, cols, 1000, 1000)
			distance[at[0]][at[1]] = 0
			for range rows * cols {
				for i := range rows {
					for j := range cols {
						for a := range rows {
							for b := range cols {
								if (i-a)*(i-a)+(j-b)*(j-b) == 1 && forest[i][j] > 0 {
									distance[i][j] = min(distance[i][j], distance[a][b]+1)
								}
							}
						}
					}
				}
			}
			want += distance[tree[0]][tree[1]]
			at = tree
		}
		if want >= 1000 {
			want = -1
		}
		seen[want < 0]++
		equal(t, cutOffTree(forest), want, forest)
	}
	ok(t, seen[true] > 50 && seen[false] > 50, seen)
}

func TestLarge(t *testing.T) {
	forest := make([][]int, 50)
	for i := range forest {
		for j := range 50 {
			forest[i] = append(forest[i], 2+(i*50+j)*1249%2500)
		}
	}
	ok(t, within(t, 1000, func() int { return cutOffTree(forest) }) > 2499)
}
