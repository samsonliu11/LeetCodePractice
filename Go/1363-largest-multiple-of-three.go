// Time: O(n)
// Space: O(n)
// Topic: Greedy, Math, Counting Sort

import "bytes"

func largestMultipleOfThree(digits []int) string {
	var counts [10]int
	sum := 0
	for _, d := range digits {
		counts[d]++
		sum += d
	}
	// Dropping one digit with the wrong remainder, or else two with the other one, always suffices.
	remove := func(remainder, amount int) bool {
		if counts[remainder]+counts[remainder+3]+counts[remainder+6] < amount {
			return false
		}
		for d := remainder; amount > 0; d += 3 {
			dropped := min(amount, counts[d])
			counts[d] -= dropped
			amount -= dropped
		}
		return true
	}
	if sum%3 > 0 && !remove(sum%3, 1) {
		remove(3-sum%3, 2)
	}
	var number []byte
	for d := 9; d >= 0; d-- {
		number = append(number, bytes.Repeat([]byte{byte('0' + d)}, counts[d])...)
	}
	if len(number) > 0 && number[0] == '0' {
		return "0"
	}
	return string(number)
}
