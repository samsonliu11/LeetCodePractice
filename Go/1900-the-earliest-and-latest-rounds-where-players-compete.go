// Time: O(n^6) as a loose bound, few thousand steps for n <= 28
// Space: O(n^3)
// Topic: Dynamic Programming, Memoization, Bitmask

func earliestAndLatest(n int, firstPlayer int, secondPlayer int) []int {
	memo := map[[3]int][2]int{}
	var play func(n, first, second int) [2]int
	play = func(n, first, second int) [2]int {
		if first+second == n+1 {
			return [2]int{1, 1}
		}
		key := [3]int{n, first, second}
		if known, found := memo[key]; found {
			return known
		}
		// Bit m of reachable[l] tells that l players before the first and m between both survive.
		reachable := make([]uint32, n/2+2)
		reachable[0] = 1
		for i := 1; i <= (n+1)/2; i++ {
			next := make([]uint32, len(reachable))
			survive := func(player int) {
				for l, middles := range reachable {
					switch {
					case middles == 0:
					case player < first:
						next[l+1] |= middles
					case first < player && player < second:
						next[l] |= middles << 1
					default:
						next[l] |= middles
					}
				}
			}
			opponent := n + 1 - i
			if i != first && i != second {
				if opponent != first && opponent != second {
					survive(i)
				}
			} else {
				survive(i)
			}
			if opponent != i {
				if opponent == first || opponent == second || i != first && i != second {
					survive(opponent)
				}
			}
			reachable = next
		}
		result := [2]int{n, 0}
		for l, middles := range reachable {
			for m := 0; middles>>m > 0; m++ {
				if middles>>m&1 == 1 {
					later := play((n+1)/2, l+1, l+m+2)
					result[0] = min(result[0], later[0]+1)
					result[1] = max(result[1], later[1]+1)
				}
			}
		}
		memo[key] = result
		return result
	}
	result := play(n, firstPlayer, secondPlayer)
	return result[:]
}
