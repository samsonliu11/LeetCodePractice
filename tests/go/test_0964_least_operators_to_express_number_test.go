package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, leastOpsExpressTarget(3, 19), 5)
	equal(t, leastOpsExpressTarget(5, 501), 8)
	equal(t, leastOpsExpressTarget(100, 100000000), 3)
}

func TestExhaustive(t *testing.T) {
	for x := 2; x <= 7; x++ {
		// Build values from signed powers of x in order of total price.
		const limit = 150
		prices, values := []int{2}, []int{1}
		for level, power := 1, x; power <= limit*x; level, power = level+1, power*x {
			prices, values = append(prices, level), append(values, power)
		}
		want := map[int]int{}
		layers := []map[int]bool{{0: true}}
		seen := map[int]bool{0: true}
		for total := 0; len(want) < limit; total++ {
			for len(layers) <= total+len(prices)+2 {
				layers = append(layers, map[int]bool{})
			}
			for v := range layers[total] {
				if total > 0 && seen[v] {
					continue
				}
				seen[v] = true
				if v > 0 && v <= limit {
					want[v] = total - 1
				}
				for i, power := range values {
					for _, to := range []int{v + power, v - power} {
						if !seen[to] && max(to, -to) <= 2*limit*x {
							layers[total+prices[i]][to] = true
						}
					}
				}
			}
		}
		for target := 1; target <= limit; target++ {
			equal(t, leastOpsExpressTarget(x, target), want[target], x, target)
		}
	}
}

func TestLarge(t *testing.T) {
	equal(t, leastOpsExpressTarget(2, 1<<27), 26)
	equal(t, leastOpsExpressTarget(100, 1), 1)
	equal(t, leastOpsExpressTarget(100, 100), 0)
	equal(t, leastOpsExpressTarget(100, 99), 2)
	equal(t, leastOpsExpressTarget(100, 200000000), 7)
	// 2^27 + 2^26 - 1
	equal(t, leastOpsExpressTarget(2, 201326591), 54)
}
