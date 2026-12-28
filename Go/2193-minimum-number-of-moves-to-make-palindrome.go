// Time: O(n log n)
// Space: O(n)
// Topic: String, Greedy, Two Pointers, Binary Indexed Tree

func minMovesToMakePalindrome(s string) int {
	n := len(s)
	var places [26][]int
	for i := range n {
		places[s[i]-'a'] = append(places[s[i]-'a'], i)
	}
	// Pair the first free letter with its last copy and send them to the outermost free slots.
	target := make([]int, n)
	for i := range target {
		target[i] = -1
	}
	slot := 0
	for i := range n {
		if target[i] >= 0 {
			continue
		}
		letters := &places[s[i]-'a']
		last := (*letters)[len(*letters)-1]
		if last == i {
			target[i] = n / 2
			continue
		}
		*letters = (*letters)[:len(*letters)-1]
		target[i], target[last] = slot, n-1-slot
		slot++
	}
	// Adjacent swaps are the inversions of the slot order.
	tree, moves := make([]int, n+1), 0
	for i, to := range target {
		moves += i
		for at := to + 1; at > 0; at &= at - 1 {
			moves -= tree[at]
		}
		for at := to + 1; at <= n; at += at & -at {
			tree[at]++
		}
	}
	return moves
}
