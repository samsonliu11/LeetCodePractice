// Time: O(n^2 log n)
// Space: O(n^2)
// Topic: Geometry, Combinatorics, Sorting

import "slices"

func countTrapezoids(points [][]int) int {
	const slopes, offsets = 1 << 24, 1 << 24
	size := len(points) * (len(points) - 1) / 2
	lines, middles := make([]int, 0, size), make([]int, 0, size)
	for i, p := range points {
		for _, q := range points[:i] {
			dx, dy := p[0]-q[0], p[1]-q[1]
			if dx < 0 || dx == 0 && dy < 0 {
				dx, dy = -dx, -dy
			}
			divisor, rest := dx, max(dy, -dy)
			for rest > 0 {
				divisor, rest = rest, divisor%rest
			}
			dx, dy = dx/divisor, dy/divisor
			slope := dx*4001 + dy + 2000
			// |dx*y - dy*x| <= 4e6 identifies the line among those of equal slope.
			lines = append(lines, slope*offsets+dx*p[1]-dy*p[0]+offsets/2)
			middles = append(middles, ((p[0]+q[0]+2000)*4001+p[1]+q[1]+2000)*slopes+slope)
		}
	}
	// Parallelograms own two pairs of parallel sides and one pair of diagonals with a common middle.
	return mixedPairs(lines, offsets) - mixedPairs(middles, slopes)
}

// mixedPairs counts pairs of distinct keys that agree on key / unit.
func mixedPairs(keys []int, unit int) int {
	slices.Sort(keys)
	total, group, same := 0, 0, 0
	for i, key := range keys {
		if i == 0 || key/unit != keys[i-1]/unit {
			group, same = 0, 0
		} else if key != keys[i-1] {
			same = 0
		}
		total += group - same
		group++
		same++
	}
	return total
}
