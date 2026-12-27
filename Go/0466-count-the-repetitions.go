// Time: O(|s1| * |s2| + n1)
// Space: O(|s2|)
// Topic: String, Greedy, Simulation

func getMaxRepetitions(s1 string, n1 int, s2 string, n2 int) int {
	// matched[i] counts the letters consumed when one copy of s1 is read with s2[i] expected next.
	matched := make([]int, len(s2))
	for i := range matched {
		for j := range len(s1) {
			if s1[j] == s2[(i+matched[i])%len(s2)] {
				matched[i]++
			}
		}
	}
	total := 0
	for range n1 {
		total += matched[total%len(s2)]
	}
	return total / (len(s2) * n2)
}
