// Time: O(nv + v^2), v = 128
// Space: O(v)
// Topic: Array, Dynamic Programming, Bit Manipulation

func maxValue(nums []int, k int) int {
	const values = 1 << 7
	n := len(nums)
	// earliest returns for every OR value the shortest prefix with k numbers that produce it.
	earliest := func(at func(int) int) [values]int {
		var fewest, inside, reached [values]int
		for v := range fewest {
			fewest[v], reached[v] = n+1, n+1
		}
		fewest[0] = 0
		for i := range n {
			x := at(i)
			for v := values - 1; v > 0; v-- {
				if v&x != x {
					continue
				}
				inside[v]++
				for rest := x; ; rest = (rest - 1) & x {
					// v without some bits of x, completed by x.
					fewest[v] = min(fewest[v], fewest[v^rest]+1)
					if rest == 0 {
						break
					}
				}
				// Any further numbers inside v can fill the group up to k.
				if fewest[v] <= k && k <= inside[v] {
					reached[v] = min(reached[v], i+1)
				}
			}
		}
		return reached
	}
	left := earliest(func(i int) int { return nums[i] })
	right := earliest(func(i int) int { return nums[n-1-i] })
	best := 0
	for a, prefix := range left {
		for b, suffix := range right {
			if prefix+suffix <= n {
				best = max(best, a^b)
			}
		}
	}
	return best
}
