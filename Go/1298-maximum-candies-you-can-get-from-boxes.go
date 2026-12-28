// Time: O(n + k + c), k = total keys, c = total contained boxes
// Space: O(n)
// Topic: Graph, Breadth-First Search, Simulation

func maxCandies(status []int, candies []int, keys [][]int, containedBoxes [][]int, initialBoxes []int) int {
	n := len(status)
	owned, unlocked, queued := make([]bool, n), make([]bool, n), make([]bool, n)
	for i, s := range status {
		unlocked[i] = s == 1
	}
	queue := make([]int, 0, n)
	push := func(box int) {
		if owned[box] && unlocked[box] && !queued[box] {
			queued[box] = true
			queue = append(queue, box)
		}
	}
	for _, box := range initialBoxes {
		owned[box] = true
		push(box)
	}
	total := 0
	for head := 0; head < len(queue); head++ {
		box := queue[head]
		total += candies[box]
		for _, key := range keys[box] {
			unlocked[key] = true
			push(key)
		}
		for _, inner := range containedBoxes[box] {
			owned[inner] = true
			push(inner)
		}
	}
	return total
}
