// Time: O(10^(n/2) * n)
// Space: O(10^(n/2))
// Topic: Hash Table, Combinatorics, Enumeration

func countGoodIntegers(n int, k int) int64 {
	factorial := [11]int{1}
	for i := 1; i <= 10; i++ {
		factorial[i] = factorial[i-1] * i
	}
	low := 1
	for range (n - 1) / 2 {
		low *= 10
	}
	seen := map[[10]int8]bool{}
	total := 0
	for half := low; half < 10*low; half++ {
		palindrome, rest := half, half
		if n%2 == 1 {
			rest /= 10
		}
		for ; rest > 0; rest /= 10 {
			palindrome = palindrome*10 + rest%10
		}
		if palindrome%k != 0 {
			continue
		}
		var counts [10]int8
		for rest := palindrome; rest > 0; rest /= 10 {
			counts[rest%10]++
		}
		if seen[counts] {
			continue
		}
		seen[counts] = true
		// Choose a nonzero first digit, then arrange the others.
		arrangements := (n - int(counts[0])) * factorial[n-1]
		for _, count := range counts {
			arrangements /= factorial[count]
		}
		total += arrangements
	}
	return int64(total)
}
