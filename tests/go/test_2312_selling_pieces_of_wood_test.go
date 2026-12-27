package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, sellingWood(3, 5, [][]int{{1, 4, 2}, {2, 2, 7}, {2, 1, 3}}), int64(19))
	equal(t, sellingWood(4, 6, [][]int{{3, 2, 10}, {1, 4, 2}, {4, 1, 3}}), int64(32))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 300; round++ {
		m, n := r.between(1, 4), r.between(1, 4)
		price := map[[2]int]int{}
		for range r.between(1, 5) {
			price[[2]int{r.between(1, m), r.between(1, n)}] = r.between(1, 20)
		}
		var prices [][]int
		for shape, p := range price {
			prices = append(prices, []int{shape[0], shape[1], p})
		}
		var cut func(h, w int) int
		cut = func(h, w int) int {
			best := price[[2]int{h, w}]
			for i := 1; i < h; i++ {
				best = max(best, cut(i, w)+cut(h-i, w))
			}
			for i := 1; i < w; i++ {
				best = max(best, cut(h, i)+cut(h, w-i))
			}
			return best
		}
		equal(t, sellingWood(m, n, prices), int64(cut(m, n)), m, n, prices)
	}
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 100, func() int64 { return sellingWood(200, 200, [][]int{{1, 1, 1000000}}) }), int64(40000000000))
}
