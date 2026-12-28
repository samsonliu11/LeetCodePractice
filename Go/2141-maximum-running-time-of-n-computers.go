// Time: O(m log(s / n)), m = batteries.length, s = total charge
// Space: O(1)
// Topic: Array, Binary Search

func maxRunTime(n int, batteries []int) int64 {
	sum := 0
	for _, b := range batteries {
		sum += b
	}
	low, high := 0, sum/n
	for low < high {
		// A battery helps for at most t minutes; that much energy can always be scheduled.
		t := (low + high + 1) / 2
		energy := 0
		for _, b := range batteries {
			energy += min(b, t)
		}
		if energy >= n*t {
			low = t
		} else {
			high = t - 1
		}
	}
	return int64(low)
}
