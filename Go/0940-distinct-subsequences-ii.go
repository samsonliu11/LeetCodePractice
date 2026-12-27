// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, String

func distinctSubseqII(s string) int {
	const mod = 1_000_000_007
	// ending[c] counts the distinct subsequences whose last letter is c.
	var ending [26]int
	total := 0
	for _, c := range s {
		extended := total + 1
		total = (total + extended - ending[c-'a'] + mod) % mod
		ending[c-'a'] = extended % mod
	}
	return total
}
