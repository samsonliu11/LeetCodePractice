// Time: O(n * b^2), b = budget
// Space: O(n * b)
// Topic: Tree, Dynamic Programming, Depth-First Search, Knapsack

import "slices"

func maxProfit(n int, present []int, future []int, hierarchy [][]int, budget int) int {
	reports := make([][]int, n+1)
	for _, edge := range hierarchy {
		reports[edge[0]] = append(reports[edge[0]], edge[1])
	}
	// best returns the profit per budget for a team without and with a discount for its head.
	var best func(v int) [2][]int
	best = func(v int) [2][]int {
		// The teams below, if v does not buy (0) or buys (1).
		below := [2][]int{make([]int, budget+1), make([]int, budget+1)}
		for _, report := range reports[v] {
			team := best(report)
			for bought := range 2 {
				for total := budget; total >= 0; total-- {
					most := 0
					for spent, profit := range team[bought][:total+1] {
						most = max(most, profit+below[bought][total-spent])
					}
					below[bought][total] = most
				}
			}
		}
		result := [2][]int{slices.Clone(below[0]), slices.Clone(below[0])}
		for discount, row := range result {
			price := present[v-1] >> discount
			for total := price; total <= budget; total++ {
				row[total] = max(row[total], below[1][total-price]+future[v-1]-price)
			}
		}
		return result
	}
	return best(1)[0][budget]
}
