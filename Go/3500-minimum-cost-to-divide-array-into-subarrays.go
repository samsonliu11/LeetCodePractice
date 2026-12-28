// Time: O(n)
// Space: O(n)
// Topic: Array, Dynamic Programming, Prefix Sum, Convex Hull Trick

func minimumCost(nums []int, cost []int, k int) int64 {
	total := 0
	for _, c := range cost {
		total += c
	}
	// Starting another part after cost prefix c charges k for all costs from there on, so a part
	// that ends at sum prefix s adds s*(costs-c) + k*(total-c): a line in s with slope -c.
	type line struct{ slope, offset int }
	at := func(l line, s int) int { return l.slope*s + l.offset }
	hull := make([]line, 1, len(nums)+1)
	hull[0] = line{0, k * total}
	head, sum, costs, best := 0, 0, 0, 0
	for i, x := range nums {
		sum += x
		costs += cost[i]
		for head+1 < len(hull) && at(hull[head+1], sum) <= at(hull[head], sum) {
			head++
		}
		best = sum*costs + at(hull[head], sum)
		next := line{-costs, best + k*(total-costs)}
		// Slopes fall, so the last line goes once the new one overtakes it too early.
		for len(hull) > head+1 {
			a, b := hull[len(hull)-2], hull[len(hull)-1]
			if (next.offset-a.offset)*(a.slope-b.slope) > (b.offset-a.offset)*(a.slope-next.slope) {
				break
			}
			hull = hull[:len(hull)-1]
		}
		hull = append(hull, next)
	}
	return int64(best)
}
