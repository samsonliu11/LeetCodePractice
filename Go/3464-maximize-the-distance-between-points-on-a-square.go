// Time: O(n log n + nk log s), s = side
// Space: O(n)
// Topic: Binary Search, Greedy, Geometry

import "slices"

func maxDistance(side int, points [][]int, k int) int {
	n := len(points)
	// Unroll the boundary clockwise from the origin; the second lap handles wrap-around.
	along := make([]int, 0, 2*n)
	for _, p := range points {
		if p[0] == 0 || p[1] == side {
			along = append(along, p[0]+p[1])
		} else {
			along = append(along, 4*side-p[0]-p[1])
		}
	}
	slices.Sort(along)
	for _, a := range along[:n] {
		along = append(along, a+4*side)
	}
	next := make([]int, 2*n)
	// Up to a distance of side, boundary and Manhattan distance agree on reaching it.
	feasible := func(distance int) bool {
		for i, j := 0, 0; i < 2*n; i++ {
			for j < 2*n && along[j]-along[i] < distance {
				j++
			}
			next[i] = j
		}
		for first := range n {
			at, limit := first, along[first]+4*side-distance
			for taken := 1; taken < k && at < 2*n; taken++ {
				at = next[at]
			}
			if at < 2*n && along[at] <= limit {
				return true
			}
		}
		return false
	}
	low, high := 1, side
	for low < high {
		middle := (low + high + 1) / 2
		if feasible(middle) {
			low = middle
		} else {
			high = middle - 1
		}
	}
	return low
}
