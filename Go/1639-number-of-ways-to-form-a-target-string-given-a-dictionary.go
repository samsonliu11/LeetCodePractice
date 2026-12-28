// Time: O(w * m + m * t), w = words.length, m = words[0].length, t = target.length
// Space: O(m + t)
// Topic: String, Dynamic Programming, Counting

func numWays(words []string, target string) int {
	const mod = 1_000_000_007
	m, length := len(words[0]), len(target)
	if length > m {
		return 0
	}
	counts := make([][26]int, m)
	for _, word := range words {
		for k := range counts {
			counts[k][word[k]-'a']++
		}
	}
	// ways[i] forms target[:i] from the columns seen so far.
	ways := make([]int, length+1)
	ways[0] = 1
	for k := range counts {
		column := &counts[k]
		// Skip lengths that cannot be reached yet or cannot be completed any more.
		for i := min(k+1, length); i > 0 && i >= length-(m-1-k); i-- {
			if count := column[target[i-1]-'a']; count > 0 {
				ways[i] = (ways[i] + ways[i-1]*count) % mod
			}
		}
	}
	return ways[length]
}
