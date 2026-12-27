// Time: O(n log n)
// Space: O(n)
// Topic: Merge Sort, Prefix Sum, Divide and Conquer

func countRangeSum(nums []int, lower int, upper int) int {
	prefix := make([]int, len(nums)+1)
	for i, x := range nums {
		prefix[i+1] = prefix[i] + x
	}
	buffer := make([]int, len(prefix))
	// count sorts sums and returns the pairs i < j with sums[j] - sums[i] in range.
	var count func(sums, spare []int) int
	count = func(sums, spare []int) int {
		if len(sums) < 2 {
			return 0
		}
		middle := len(sums) / 2
		left, right := sums[:middle], sums[middle:]
		total := count(left, spare[:middle]) + count(right, spare[middle:])
		low, high := 0, 0
		for _, start := range left {
			for low < len(right) && right[low]-start < lower {
				low++
			}
			for high < len(right) && right[high]-start <= upper {
				high++
			}
			total += high - low
		}
		copy(spare, sums)
		left, right = spare[:middle], spare[middle:]
		for i := range sums {
			if len(right) == 0 || len(left) > 0 && left[0] <= right[0] {
				sums[i], left = left[0], left[1:]
			} else {
				sums[i], right = right[0], right[1:]
			}
		}
		return total
	}
	return count(prefix, buffer)
}
