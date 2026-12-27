// Time: O(n^2)
// Space: O(n^2)
// Topic: Dynamic Programming, Hash Table

func numberOfArithmeticSlices(nums []int) int {
	total := 0
	// ending[i][d] counts progressions of at least two elements that end at i with difference d.
	ending := make([]map[int]int, len(nums))
	for i, x := range nums {
		ending[i] = make(map[int]int, i)
		for j, y := range nums[:i] {
			longer := ending[j][x-y]
			total += longer
			ending[i][x-y] += longer + 1
		}
	}
	return total
}
