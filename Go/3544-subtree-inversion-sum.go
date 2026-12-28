// Time: O(nk)
// Space: O(nk)
// Topic: Tree, Dynamic Programming

func subtreeInversionSum(edges [][]int, nums []int, k int) int64 {
	n := len(nums)
	links := make([][]int, n)
	for _, e := range edges {
		links[e[0]] = append(links[e[0]], e[1])
		links[e[1]] = append(links[e[1]], e[0])
	}
	parent, order := make([]int, n), make([]int, 1, n)
	parent[0] = -1
	for i := 0; i < len(order); i++ {
		for _, u := range links[order[i]] {
			if u != parent[order[i]] {
				parent[u] = order[i]
				order = append(order, u)
			}
		}
	}

	// Entry d of a node collects the best sums of its children when the nearest inverted
	// ancestor of the children is d+1 edges away (k or more for the last entry).
	// plus assumes an even number of inversions above, minus an odd number.
	plus, minus := make([]int64, n*k), make([]int64, n*k)
	for i := n - 1; ; i-- {
		v := order[i]
		x := int64(nums[v])
		evens, odds := plus[v*k:(v+1)*k], minus[v*k:(v+1)*k]
		// Only a node at distance k or more may be inverted.
		freeEven := max(x+evens[k-1], odds[0]-x)
		freeOdd := max(odds[k-1]-x, evens[0]+x)
		if i == 0 {
			return freeEven
		}
		p := parent[v] * k
		for d := range k - 1 {
			plus[p+d] += x + evens[d+1]
			minus[p+d] += odds[d+1] - x
		}
		plus[p+k-1] += freeEven
		minus[p+k-1] += freeOdd
	}
}
