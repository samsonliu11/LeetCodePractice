// Time: O(n)
// Space: O(n)
// Topic: Hash Table, Graph, Breadth-First Search

func minJumps(arr []int) int {
	n := len(arr)
	last := make(map[int]int, n)
	previous := make([]int, n)
	for i, x := range arr {
		if at, found := last[x]; found {
			previous[i] = at
		} else {
			previous[i] = -1
		}
		last[x] = i
	}
	steps := make([]int, n)
	for i := range steps {
		steps[i] = -1
	}
	steps[0] = 0
	queue := make([]int, 1, n)
	for head := 0; steps[n-1] < 0; head++ {
		i := queue[head]
		visit := func(j int) {
			if j >= 0 && j < n && steps[j] < 0 {
				steps[j] = steps[i] + 1
				queue = append(queue, j)
			}
		}
		visit(i - 1)
		visit(i + 1)
		// The first index of a value reaches all its copies, so the list is walked only once.
		if at, found := last[arr[i]]; found {
			for ; at >= 0; at = previous[at] {
				visit(at)
			}
			delete(last, arr[i])
		}
	}
	return steps[n-1]
}
