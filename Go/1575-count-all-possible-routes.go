// Time: O(n^2 * fuel)
// Space: O(n * fuel)
// Topic: Dynamic Programming, Graph

func countRoutes(locations []int, start int, finish int, fuel int) int {
	const mod = 1_000_000_007
	// routes[f][i] counts routes from city i to finish that use at most f units of fuel.
	routes := make([][]int, fuel+1)
	for f := range routes {
		routes[f] = make([]int, len(locations))
		for i, from := range locations {
			total := 0
			if i == finish {
				total = 1
			}
			for j, to := range locations {
				if cost := max(from-to, to-from); i != j && cost <= f {
					total += routes[f-cost][j]
				}
			}
			routes[f][i] = total % mod
		}
	}
	return routes[fuel][start]
}
