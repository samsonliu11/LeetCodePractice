// Time: O(n * m^3 * k)
// Space: O(m^2 * k)
// Topic: Array, Dynamic Programming, Combinatorics, Bit Manipulation

import "math/bits"

func magicalSum(m int, k int, nums []int) int {
	const mod = 1_000_000_007
	const size = 31
	// inverse[c] is 1/c!; dividing by it counts the orders of equal indices only once.
	var inverse [size + 1]int
	inverse[0], inverse[1] = 1, 1
	for i := 2; i <= m; i++ {
		inverse[i] = (mod - mod/i) * inverse[mod%i] % mod
	}
	orders := 1
	for i := 1; i <= m; i++ {
		inverse[i] = inverse[i] * inverse[i-1] % mod
		orders = orders * i % mod
	}
	// ways[used][carry][ones] adds up the products after the bits below the current index.
	type table [size][size][size]int
	ways, next := &table{}, &table{}
	ways[0][0][0] = 1
	for _, x := range nums {
		*next = table{}
		var weight [size]int
		power := 1
		for count := 0; count <= m; count++ {
			weight[count] = power * inverse[count] % mod
			power = power * x % mod
		}
		for used := 0; used <= m; used++ {
			for carry := 0; carry <= used; carry++ {
				for ones := 0; ones <= min(k, used); ones++ {
					value := ways[used][carry][ones]
					if value == 0 {
						continue
					}
					for count := 0; used+count <= m; count++ {
						sum := carry + count
						if total := ones + sum&1; total <= k {
							entry := &next[used+count][sum/2][total]
							*entry = (*entry + value*weight[count]) % mod
						}
					}
				}
			}
		}
		ways, next = next, ways
	}
	total := 0
	for carry := range size {
		if left := k - bits.OnesCount(uint(carry)); left >= 0 {
			total += ways[m][carry][left]
		}
	}
	return total % mod * orders % mod
}
