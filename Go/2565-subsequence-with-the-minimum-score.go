// Time: O(n + m)
// Space: O(m)
// Topic: Two Pointers, Greedy, String

func minimumScore(s string, t string) int {
	n, m := len(s), len(t)
	// t[j:] fits into s[i:] exactly when i <= latest[j]; -1 means it never fits.
	latest := make([]int, m+1)
	latest[m] = n
	at := n
	for j := m - 1; j >= 0; j-- {
		for at--; at >= 0 && s[at] != t[j]; at-- {
		}
		at = max(at, -1)
		latest[j] = at
	}
	// Removing everything between two removed characters is free, so t keeps t[:i] and t[j:].
	best := m
	for i, j, used := 0, 0, 0; ; i++ {
		for j = max(j, i); latest[j] < used; j++ {
		}
		best = min(best, j-i)
		if i == m {
			return best
		}
		for used < n && s[used] != t[i] {
			used++
		}
		if used == n {
			return best
		}
		used++
	}
}
