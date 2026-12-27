// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming

func countVowelPermutation(n int) int {
	const mod = 1_000_000_007
	a, e, i, o, u := 1, 1, 1, 1, 1
	for range n - 1 {
		// Each count sums the vowels that may precede the letter.
		a, e, i, o, u = (e+i+u)%mod, (a+i)%mod, (e+o)%mod, i, (i+o)%mod
	}
	return (a + e + i + o + u) % mod
}
