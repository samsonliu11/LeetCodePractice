// Time: O(mnk)
// Space: O(nk)
// Topic: Matrix, Dynamic Programming, Math

func numberOfPaths(grid [][]int, k int) int {
	const mod = 1_000_000_007
	cols := len(grid[0])
	// ways[c*k+s] counts paths to column c of the current row with sum s modulo k.
	ways, shifted := make([]int, cols*k), make([]int, k)
	for r, row := range grid {
		for c, value := range row {
			here := ways[c*k : (c+1)*k]
			if r == 0 && c == 0 {
				here[value%k] = 1
				continue
			}
			copy(shifted, here)
			if c > 0 {
				for s, count := range ways[(c-1)*k : c*k] {
					shifted[s] += count
					if shifted[s] >= mod {
						shifted[s] -= mod
					}
				}
			}
			cut := k - value%k
			copy(here[k-cut:], shifted[:cut])
			copy(here, shifted[cut:])
		}
	}
	return ways[(cols-1)*k]
}
