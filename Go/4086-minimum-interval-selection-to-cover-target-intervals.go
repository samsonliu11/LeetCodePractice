// Time: O(a + t + V), where V bounds the coordinates
// Space: O(V)
// Topic: Greedy, Intervals, Array

func minSelection(availableIntervals [][]int, targetIntervals [][]int) int {
	limit := 0
	for _, interval := range targetIntervals {
		limit = max(limit, interval[1])
	}
	// reach[x] is the largest end among intervals starting at or before x, and wanted[x] the
	// largest end of a target starting at x.
	reach, wanted := make([]int, limit+1), make([]int, limit+1)
	for _, interval := range availableIntervals {
		if start := interval[0]; start <= limit {
			reach[start] = max(reach[start], interval[1])
		}
	}
	for _, interval := range targetIntervals {
		wanted[interval[0]] = max(wanted[interval[0]], interval[1])
	}
	for x := 1; x <= limit; x++ {
		reach[x] = max(reach[x], reach[x-1])
	}
	count, covered := 0, 0
	for start, end := range wanted {
		if end == 0 {
			continue
		}
		if covered < start {
			if reach[start] < start {
				return -1
			}
			covered = reach[start]
			count++
		}
		// Real points just above covered need an interval that starts no later than covered.
		for covered < end {
			if reach[covered] == covered {
				return -1
			}
			covered = reach[covered]
			count++
		}
	}
	return count
}
