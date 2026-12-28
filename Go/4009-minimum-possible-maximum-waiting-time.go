// Time: O(n * f * d), f = largest fuel amount, d = largest demand
// Space: O(f * d)
// Topic: Array, Dynamic Programming, Simulation

func minMaxWaitingTime(demand []int, fuel []int) int {
	const fuels, busy, unreachable = 51, 21, 100
	// worst[j][left][rest] is the smallest maximal wait once a car has just started at dispenser j,
	// with left fuel remaining in dispenser 0 and the other dispenser occupied for rest seconds.
	type table [2][fuels][busy]int8
	var empty table
	for j := range empty {
		for left := range empty[j] {
			for rest := range empty[j][left] {
				empty[j][left][rest] = unreachable
			}
		}
	}
	current := empty
	if demand[0] <= fuel[0] {
		current[0][fuel[0]-demand[0]][0] = 0
	}
	if demand[0] <= fuel[1] {
		current[1][fuel[0]][0] = 0
	}
	answer, used := -1, 0
	for i := 0; ; i++ {
		used += demand[i]
		best := unreachable
		next := empty
		for j := range current {
			for left := range current[j] {
				for rest, wait := range current[j][left] {
					if wait == unreachable {
						continue
					}
					best = min(best, int(wait))
					if i+1 == len(demand) {
						continue
					}
					remaining := [2]int{left, fuel[0] + fuel[1] - used - left}
					for to := range 2 {
						if remaining[to] < demand[i+1] {
							continue
						}
						// The new car waits for its dispenser while the other one runs down.
						delay, other := demand[i], rest
						if to != j {
							delay, other = other, delay
						}
						after := left
						if to == 0 {
							after -= demand[i+1]
						}
						cell := &next[to][after][max(other-delay, 0)]
						*cell = min(*cell, max(wait, int8(delay)))
					}
				}
			}
		}
		if best == unreachable {
			return answer
		}
		answer = best
		if i+1 == len(demand) {
			return answer
		}
		current = next
	}
}
