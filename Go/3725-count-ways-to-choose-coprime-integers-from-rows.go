// Time: O(m * (n + V log V)), where V = 150 bounds the values
// Space: O(V)
// Topic: Number Theory, Inclusion-Exclusion, Combinatorics

func countCoprime(mat [][]int) int {
	const mod, values = 1_000_000_007, 151
	// ways[d] counts choices in which every number is divisible by d.
	var ways [values]int
	for d := range ways {
		ways[d] = 1
	}
	for _, row := range mat {
		var counts [values]int
		for _, x := range row {
			counts[x]++
		}
		for d := 1; d < values; d++ {
			divisible := 0
			for x := d; x < values; x += d {
				divisible += counts[x]
			}
			ways[d] = ways[d] * divisible % mod
		}
	}
	// Remove the choices whose greatest common divisor is a larger multiple of d.
	for d := values - 1; d > 0; d-- {
		for multiple := 2 * d; multiple < values; multiple += d {
			ways[d] += mod - ways[multiple]
		}
		ways[d] %= mod
	}
	return ways[1]
}
