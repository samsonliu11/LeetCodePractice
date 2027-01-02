// Time: O(n * (n + m) log (n + m))
// Space: O(n + m)
// Topic: Graph, Shortest Path, Heap

func minCost(n int, prices []int, roads [][]int) []int {
	type arc struct{ to, cost int }
	type entry struct{ cost, node int }
	// Node v is shop v with empty hands and node n+v is the same shop with apples.
	arcs := make([][]arc, 2*n)
	for _, r := range roads {
		u, v, cost, loaded := r[0], r[1], r[2], r[2]*r[3]
		arcs[u] = append(arcs[u], arc{v, cost})
		arcs[v] = append(arcs[v], arc{u, cost})
		arcs[n+u] = append(arcs[n+u], arc{n + v, loaded})
		arcs[n+v] = append(arcs[n+v], arc{n + u, loaded})
	}
	for v, price := range prices {
		arcs[v] = append(arcs[v], arc{n + v, price})
	}

	var heap []entry
	push := func(e entry) {
		i := len(heap)
		heap = append(heap, e)
		for i > 0 && heap[(i-1)/2].cost > e.cost {
			heap[i] = heap[(i-1)/2]
			i = (i - 1) / 2
		}
		heap[i] = e
	}
	pop := func() entry {
		top, e := heap[0], heap[len(heap)-1]
		heap = heap[:len(heap)-1]
		if len(heap) == 0 {
			return top
		}
		i := 0
		for child := 1; child < len(heap); child = 2*i + 1 {
			if child+1 < len(heap) && heap[child+1].cost < heap[child].cost {
				child++
			}
			if heap[child].cost >= e.cost {
				break
			}
			heap[i] = heap[child]
			i = child
		}
		heap[i] = e
		return top
	}

	answer := make([]int, n)
	best := make([]int, 2*n)
	for home := range n {
		// Buying locally bounds the answer, so costlier states are never queued.
		for v := range best {
			best[v] = prices[home]
		}
		best[home] = 0
		heap = append(heap[:0], entry{0, home})
		for len(heap) > 0 {
			e := pop()
			if e.node == n+home {
				break
			}
			if e.cost > best[e.node] {
				continue
			}
			for _, a := range arcs[e.node] {
				if cost := e.cost + a.cost; cost < best[a.to] {
					best[a.to] = cost
					push(entry{cost, a.to})
				}
			}
		}
		answer[home] = best[n+home]
	}
	return answer
}
