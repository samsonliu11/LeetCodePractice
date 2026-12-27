// Time: O(mn)
// Space: O(n)
// Topic: Dynamic Programming, Matrix

import "math"

func calculateMinimumHP(dungeon [][]int) int {
	cols := len(dungeon[0])
	// need[c] is the health required on entering column c of the current row.
	need := make([]int, cols+1)
	for c := range need {
		need[c] = math.MaxInt
	}
	need[cols-1] = 1
	for r := len(dungeon) - 1; r >= 0; r-- {
		for c := cols - 1; c >= 0; c-- {
			need[c] = max(1, min(need[c], need[c+1])-dungeon[r][c])
		}
	}
	return need[0]
}
