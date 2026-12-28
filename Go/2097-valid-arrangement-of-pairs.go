// Time: O(n)
// Space: O(n)
// Topic: Graph, Eulerian Path

func validArrangement(pairs [][]int) [][]int {
	n := len(pairs)
	index := make(map[int]int, n+1)
	var label []int
	id := func(x int) int {
		v, found := index[x]
		if !found {
			v = len(label)
			index[x] = v
			label = append(label, x)
		}
		return v
	}
	from, to := make([]int, n), make([]int, n)
	for i, p := range pairs {
		from[i], to[i] = id(p[0]), id(p[1])
	}
	// Outgoing edges form a linked list per vertex, threaded through next.
	head, next := make([]int, len(label)), make([]int, n)
	surplus := make([]int, len(label))
	for v := range head {
		head[v] = -1
	}
	for i := range n {
		next[i] = head[from[i]]
		head[from[i]] = i
		surplus[from[i]]++
		surplus[to[i]]--
	}
	start := from[0]
	for v, s := range surplus {
		if s == 1 {
			start = v
		}
	}

	// Hierholzer: vertices leave the stack in reverse trail order.
	stack := make([]int, 1, n+1)
	stack[0] = start
	result := make([][]int, n)
	at, last := n, -1
	for len(stack) > 0 {
		v := stack[len(stack)-1]
		if e := head[v]; e >= 0 {
			head[v] = next[e]
			stack = append(stack, to[e])
			continue
		}
		stack = stack[:len(stack)-1]
		if last >= 0 {
			at--
			result[at] = []int{label[v], label[last]}
		}
		last = v
	}
	return result
}
