// Time: O(n * goal)
// Space: O(n)
// Topic: Dynamic Programming, Combinatorics

func numMusicPlaylists(n int, goal int, k int) int {
	const mod = 1_000_000_007
	// ways[j] counts playlists of the current length that use exactly j different songs.
	ways := make([]int, n+1)
	ways[0] = 1
	for range goal {
		for j := n; j > 0; j-- {
			// Append a new song, or repeat one that is not among the last k.
			ways[j] = (ways[j-1]*(n-j+1) + ways[j]*max(0, j-k)) % mod
		}
		ways[0] = 0
	}
	return ways[n]
}
