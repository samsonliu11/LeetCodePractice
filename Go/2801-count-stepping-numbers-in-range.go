// Time: O(n * d), n = high.length, d = 10
// Space: O(n * d)
// Topic: String, Digit Dynamic Programming

func countSteppingNumbers(low string, high string) int {
	const mod = 1_000_000_007
	// ways[r][d] counts how a number can go on for r more digits after digit d-1;
	// the borders at 0 and 11 stay zero.
	ways := make([][12]int, len(high))
	for r := range ways {
		for d := 1; d <= 10; d++ {
			if r == 0 {
				ways[r][d] = 1
			} else {
				ways[r][d] = (ways[r-1][d-1] + ways[r-1][d+1]) % mod
			}
		}
	}
	// below counts the stepping numbers less than limit and tells whether limit is one.
	below := func(limit string) (int, int) {
		total := 0
		for size := 1; size < len(limit); size++ {
			for d := 1; d <= 9; d++ {
				total += ways[size-1][d+1]
			}
		}
		for i := range len(limit) {
			digit, left := int(limit[i]-'0'), len(limit)-1-i
			if i == 0 {
				for d := 1; d < digit; d++ {
					total += ways[left][d+1]
				}
				continue
			}
			previous := int(limit[i-1] - '0')
			for _, d := range []int{previous - 1, previous + 1} {
				if d < digit {
					total += ways[left][d+1]
				}
			}
			if digit != previous-1 && digit != previous+1 {
				return total, 0
			}
		}
		return total, 1
	}
	start, _ := below(low)
	end, last := below(high)
	return ((end+last-start)%mod + mod) % mod
}
