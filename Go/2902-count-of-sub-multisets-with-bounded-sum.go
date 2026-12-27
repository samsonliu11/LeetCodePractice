// Time: O(n + S * sqrt(S)), where S bounds the total sum
// Space: O(S)
// Topic: Dynamic Programming, Knapsack, Counting

func countSubMultisets(nums []int, l int, r int) int {
	const mod = 1_000_000_007
	total := 0
	occurrences := map[int]int{}
	for _, x := range nums {
		total += x
		occurrences[x]++
	}
	if l > total {
		return 0
	}
	r = min(r, total)
	ways := make([]int, r+1)
	ways[0] = 1
	// Distinct positive values number O(sqrt(S)). Each multiplies the generating function by
	// (1 - z^(x(c+1))) / (1 - z^x), applied in two passes.
	for x, count := range occurrences {
		if x == 0 {
			continue
		}
		for sum := x; sum <= r; sum++ {
			ways[sum] += ways[sum-x]
			if ways[sum] >= mod {
				ways[sum] -= mod
			}
		}
		for sum := r; sum >= x*(count+1); sum-- {
			ways[sum] -= ways[sum-x*(count+1)]
			if ways[sum] < 0 {
				ways[sum] += mod
			}
		}
	}
	result := 0
	for _, w := range ways[l:] {
		result += w
	}
	return result % mod * (occurrences[0] + 1) % mod
}
