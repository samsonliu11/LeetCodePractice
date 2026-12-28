// Time: O(m^2 * n), m = strs[0].length
// Space: O(m)
// Topic: Array, String, Dynamic Programming

func minDeletionSize(strs []string) int {
	m := len(strs[0])
	// kept[j] is the largest number of kept columns that ends with column j.
	kept := make([]int, m)
	longest := 0
	for j := range kept {
		for i := range j {
			if kept[i] <= kept[j]-1 {
				continue
			}
			ordered := true
			for _, row := range strs {
				if row[i] > row[j] {
					ordered = false
					break
				}
			}
			if ordered {
				kept[j] = kept[i] + 1
			}
		}
		kept[j] = max(kept[j], 1)
		longest = max(longest, kept[j])
	}
	return m - longest
}
