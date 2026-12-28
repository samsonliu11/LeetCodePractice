// Time: O(n log n)
// Space: O(n)
// Topic: Array, Stack, Sorting, Simulation

import "slices"

func survivedRobotsHealths(positions []int, healths []int, directions string) []int {
	order := make([]int, len(positions))
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(order, func(a, b int) int { return positions[a] - positions[b] })
	health := slices.Clone(healths)
	var moving []int // robots going right that are still alive, the nearest one last
	for _, robot := range order {
		if directions[robot] == 'R' {
			moving = append(moving, robot)
			continue
		}
		for len(moving) > 0 && health[robot] > 0 {
			other := moving[len(moving)-1]
			if health[other] > health[robot] {
				health[other]--
				health[robot] = 0
				break
			}
			moving = moving[:len(moving)-1]
			if health[other] == health[robot] {
				health[robot] = 0
			} else {
				health[robot]--
			}
			health[other] = 0
		}
	}
	survivors := []int{}
	for _, h := range health {
		if h > 0 {
			survivors = append(survivors, h)
		}
	}
	return survivors
}
