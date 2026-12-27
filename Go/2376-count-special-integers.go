// Time: O(log^2 n)
// Space: O(log n)
// Topic: Digit Dynamic Programming, Combinatorics

func countSpecialNumbers(n int) int {
	var digits []int
	for x := n; x > 0; x /= 10 {
		digits = append(digits, x%10)
	}
	size, count := len(digits), 0
	// ways is the number of fillings of the free positions after a prefix with k digits.
	ways := func(k int) int {
		total := 1
		for i := k; i < size; i++ {
			total *= 10 - i
		}
		return total
	}
	// Shorter numbers: nine leading digits, then any arrangement of the other nine.
	for shorter, block := 1, 9; shorter < size; shorter++ {
		count += block
		block *= 10 - shorter
	}
	var used [10]bool
	for k := range size {
		digit := digits[size-1-k]
		for d := range digit {
			if !used[d] && k+d > 0 {
				count += ways(k + 1)
			}
		}
		if used[digit] {
			return count
		}
		used[digit] = true
	}
	return count + 1
}
