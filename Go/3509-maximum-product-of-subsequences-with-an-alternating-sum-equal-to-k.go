// Time: O(n * p * s / w), p = products up to limit, s = range of sums, w = 64
// Space: O(p * s / w)
// Topic: Array, Dynamic Programming, Bitset

func maxProduct(nums []int, k int, limit int) int {
	// At most 75 numbers of up to 12 count with each sign.
	const offset, words = 900, 29
	if k < -offset || k > offset {
		return -1
	}
	type sums [words]uint64
	// Products of numbers up to 12 below the limit are few. Slot 0 stands for the product 0 and
	// the last slot for everything above the limit, which only a zero can rescue.
	products := []int{0}
	slot := make([]int, limit+1)
	for product := 1; product <= limit; product++ {
		rest := product
		for _, p := range []int{2, 3, 5, 7, 11} {
			for rest%p == 0 {
				rest /= p
			}
		}
		if rest == 1 {
			slot[product] = len(products)
			products = append(products, product)
		}
	}
	over := len(products)
	products = append(products, limit+1)
	// state[odd][slot] is the set of sums over subsequences of odd or even length.
	var state, next [2][]sums
	for odd := range 2 {
		state[odd], next[odd] = make([]sums, len(products)), make([]sums, len(products))
	}
	for _, x := range nums {
		for odd := range 2 {
			copy(next[odd], state[odd])
		}
		for i, product := range products {
			to := over
			if x == 0 {
				to = 0
			} else if product*x <= limit {
				to = slot[product*x]
			}
			// Even positions add x, odd positions subtract it.
			target := &next[1][to]
			for w, word := range state[0][i] {
				target[w] |= word << x
				if w+1 < words {
					target[w+1] |= word >> (64 - x)
				}
			}
			target = &next[0][to]
			for w, word := range state[1][i] {
				target[w] |= word >> x
				if w > 0 {
					target[w-1] |= word << (64 - x)
				}
			}
		}
		alone := over
		if x <= limit {
			alone = slot[x]
		}
		next[1][alone][(offset+x)/64] |= 1 << ((offset + x) % 64)
		state, next = next, state
	}
	for i := over - 1; i >= 0; i-- {
		if (state[0][i][(offset+k)/64]|state[1][i][(offset+k)/64])>>((offset+k)%64)&1 == 1 {
			return products[i]
		}
	}
	return -1
}
