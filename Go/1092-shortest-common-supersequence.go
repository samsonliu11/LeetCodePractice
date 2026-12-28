// Time: O(mn)
// Space: O(mn)
// Topic: String, Dynamic Programming

func shortestCommonSupersequence(str1 string, str2 string) string {
	m, n := len(str1), len(str2)
	width := n + 1
	// common[i*width+j] is the longest common subsequence of str1[i:] and str2[j:].
	common := make([]int16, (m+1)*width)
	for i := m - 1; i >= 0; i-- {
		row, below := common[i*width:(i+1)*width], common[(i+1)*width:]
		for j := n - 1; j >= 0; j-- {
			if str1[i] == str2[j] {
				row[j] = below[j+1] + 1
			} else {
				row[j] = max(below[j], row[j+1])
			}
		}
	}
	merged := make([]byte, 0, m+n-int(common[0]))
	i, j := 0, 0
	for i < m && j < n {
		switch {
		case str1[i] == str2[j]:
			merged = append(merged, str1[i])
			i++
			j++
		case common[(i+1)*width+j] >= common[i*width+j+1]:
			merged = append(merged, str1[i])
			i++
		default:
			merged = append(merged, str2[j])
			j++
		}
	}
	merged = append(merged, str1[i:]...)
	return string(append(merged, str2[j:]...))
}
