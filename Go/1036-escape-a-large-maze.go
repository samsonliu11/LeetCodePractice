// Time: O(b^2), where b is the number of blocked squares
// Space: O(b^2)
// Topic: Breadth-First Search, Hash Table, Geometry

func isEscapePossible(blocked [][]int, source []int, target []int) bool {
	const side = 1_000_000
	walls := make(map[[2]int]bool, len(blocked))
	for _, square := range blocked {
		walls[[2]int{square[0], square[1]}] = true
	}
	// b squares together with the border enclose at most b(b-1)/2 squares.
	limit := len(blocked) * (len(blocked) - 1) / 2
	// explore reports whether it met the goal and whether it is too large to be enclosed.
	explore := func(from, goal []int) (met, free bool) {
		queue := [][2]int{{from[0], from[1]}}
		seen := map[[2]int]bool{queue[0]: true}
		for head := 0; head < len(queue) && len(queue) <= limit; head++ {
			for _, d := range [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
				next := [2]int{queue[head][0] + d[0], queue[head][1] + d[1]}
				if min(next[0], next[1]) < 0 || max(next[0], next[1]) >= side || walls[next] || seen[next] {
					continue
				}
				if next[0] == goal[0] && next[1] == goal[1] {
					return true, true
				}
				seen[next] = true
				queue = append(queue, next)
			}
		}
		return false, len(queue) > limit
	}
	met, free := explore(source, target)
	if met || !free {
		return met
	}
	_, free = explore(target, source)
	return free
}
