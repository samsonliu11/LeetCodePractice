// Time: O((row + column) * min(row, column))
// Space: O(row + column)
// Topic: Combinatorics, Math, Greedy

func kthSmallestPath(destination []int, k int) string {
	choose := func(n, r int) int {
		ways := 1
		for i := 1; i <= r; i++ {
			ways = ways * (n - r + i) / i
		}
		return ways
	}
	down, right := destination[0], destination[1]
	path := make([]byte, 0, down+right)
	for down+right > 0 {
		// Every path starting with H precedes every path starting with V.
		starting := 0
		if right > 0 {
			starting = choose(down+right-1, down)
		}
		if k <= starting {
			path = append(path, 'H')
			right--
		} else {
			k -= starting
			path = append(path, 'V')
			down--
		}
	}
	return string(path)
}
