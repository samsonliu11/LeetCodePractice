// Time: O(n + S log log S), where S is the sum of all values
// Space: O(n + S)
// Topic: Tree, Number Theory, Depth-First Search

func componentValue(nums []int, edges [][]int) int {
	adjacent := make([][]int, len(nums))
	total := 0
	for _, x := range nums {
		total += x
	}
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], e[1])
		adjacent[e[1]] = append(adjacent[e[1]], e[0])
	}
	occurrences := make([]int, total+1)
	var sum func(v, from int) int
	sum = func(v, from int) int {
		s := nums[v]
		for _, u := range adjacent[v] {
			if u != from {
				s += sum(u, v)
			}
		}
		occurrences[s]++
		return s
	}
	sum(0, -1)
	// Splitting into parts of the given value works exactly when the number of subtree sums
	// divisible by it equals the number of parts.
	for value := 1; value < total; value++ {
		if total%value != 0 {
			continue
		}
		roots := 0
		for s := value; s <= total; s += value {
			roots += occurrences[s]
		}
		if roots == total/value {
			return roots - 1
		}
	}
	return 0
}
