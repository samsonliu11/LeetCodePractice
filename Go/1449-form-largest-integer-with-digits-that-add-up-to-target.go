// Time: O(target)
// Space: O(target)
// Topic: Array, Dynamic Programming, Greedy

import "math"

func largestNumber(cost []int, target int) string {
	// digits[t] is the largest number of digits with total cost t, or negative if there is none.
	digits := make([]int, target+1)
	for t := 1; t <= target; t++ {
		digits[t] = math.MinInt32
		for _, c := range cost {
			if c <= t {
				digits[t] = max(digits[t], digits[t-c]+1)
			}
		}
	}
	if digits[target] < 0 {
		return "0"
	}
	// Longer numbers win; among those take the largest digit that keeps the length.
	number := make([]byte, 0, digits[target])
	for left := target; left > 0; {
		for d := len(cost); d > 0; d-- {
			if c := cost[d-1]; c <= left && digits[left-c] == digits[left]-1 {
				number = append(number, '0'+byte(d))
				left -= c
				break
			}
		}
	}
	return string(number)
}
