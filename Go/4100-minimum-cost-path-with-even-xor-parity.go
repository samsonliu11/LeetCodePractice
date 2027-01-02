// Time: O(n)
// Space: O(n)
// Topic: Tree, Dynamic Programming, Bit Manipulation

import "math/bits"

func minActivationCost(edges [][]int, values []int) int {
	const inf = 1 << 60
	n := len(values)
	// Arc 2i leaves edges[i][0] and arc 2i+1 leaves edges[i][1]; arcs are stored plus one.
	first, next := make([]int32, n), make([]int32, 2*len(edges))
	for i, e := range edges {
		for side := range 2 {
			next[2*i+side] = first[e[side]]
			first[e[side]] = int32(2*i + side + 1)
		}
	}
	// The parity of a XOR is the XOR of parities, so each value reduces to one bit.
	// down[v][q] is the cheapest path of parity q from v into the processed part below it.
	down := make([][2]int, n)
	parity := make([]int, n)
	for v, x := range values {
		parity[v] = bits.OnesCount(uint(x)) & 1
		down[v][1-parity[v]] = inf
	}
	up := make([]int32, n)
	order := make([]int, 1, n)
	for head := 0; head < len(order); head++ {
		v := order[head]
		for arc := first[v]; arc > 0; arc = next[arc-1] {
			// The reverse arc of a child leads back up and must not be followed from it.
			if back := (arc - 1) ^ 1 + 1; arc != up[v] {
				child := edges[(arc-1)/2][(arc-1)&1^1]
				up[child] = back
				order = append(order, child)
			}
		}
	}
	best := inf
	for i := n - 1; i > 0; i-- {
		child := order[i]
		e := edges[(up[child]-1)/2]
		v, cost := e[(up[child]-1)&1^1], e[2]
		// Halves of equal parity join into an even path; v is counted in its own half only.
		for q := range 2 {
			best = min(best, down[v][q]+cost+down[child][q])
		}
		for q := range 2 {
			down[v][q^parity[v]] = min(down[v][q^parity[v]], cost+down[child][q])
		}
	}
	if best == inf {
		return -1
	}
	return best
}
