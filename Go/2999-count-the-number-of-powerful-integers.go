// Time: O(log(finish))
// Space: O(log(finish))
// Topic: Digit Dynamic Programming, Combinatorics

import "strconv"

func numberOfPowerfulInt(start int64, finish int64, limit int, s string) int64 {
	suffix, _ := strconv.Atoi(s)
	scale := 1
	for range s {
		scale *= 10
	}
	upTo := func(x int) int {
		// Powerful numbers are the prefixes 0..prefix with valid digits, each followed by s.
		prefix := x / scale
		if x%scale < suffix {
			prefix--
		}
		if prefix < 0 {
			return 0
		}
		// Valid prefixes correspond to numbers in base limit+1.
		count, capped := 0, false
		for _, c := range strconv.Itoa(prefix) {
			digit := int(c - '0')
			if capped || digit > limit {
				digit, capped = limit, true
			}
			count = count*(limit+1) + digit
		}
		return count + 1
	}
	return int64(upTo(int(finish)) - upTo(int(start)-1))
}
