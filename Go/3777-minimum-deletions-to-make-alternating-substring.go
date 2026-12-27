// Time: O(n + q log n)
// Space: O(n)
// Topic: Binary Indexed Tree, String

func minDeletions(s string, queries [][]int) []int {
	n := len(s)
	// same[i] is 1 when characters i-1 and i match; each such pair costs one deletion.
	same, tree := make([]int, n+1), make([]int, n+1)
	for i := 1; i < n; i++ {
		if s[i] == s[i-1] {
			same[i] = 1
			tree[i]++
		}
		if next := i + i&-i; next <= n {
			tree[next] += tree[i]
		}
	}
	prefix := func(i int) int {
		total := 0
		for ; i > 0; i &= i - 1 {
			total += tree[i]
		}
		return total
	}
	answer := []int{}
	for _, q := range queries {
		if q[0] == 2 {
			answer = append(answer, prefix(q[2])-prefix(q[1]))
			continue
		}
		for i := max(1, q[1]); i <= min(n-1, q[1]+1); i++ {
			change := 1 - 2*same[i]
			same[i] += change
			for j := i; j <= n; j += j & -j {
				tree[j] += change
			}
		}
	}
	return answer
}
