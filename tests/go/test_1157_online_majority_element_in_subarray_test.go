package solution

import "testing"

func TestExample(t *testing.T) {
	target := Constructor([]int{1, 1, 2, 2, 1, 1})
	equal(t, target.Query(0, 5, 4), 1)
	equal(t, target.Query(0, 3, 3), -1)
	equal(t, target.Query(2, 3, 2), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 300 {
		arr := r.ints(r.between(1, 14), 1, r.pick(2, 4, 20000))
		target := Constructor(arr)
		for left := range arr {
			counts := map[int]int{}
			for right := left; right < len(arr); right++ {
				counts[arr[right]]++
				size := right - left + 1
				for threshold := size/2 + 1; threshold <= size; threshold++ {
					want := -1
					for x, count := range counts {
						if count >= threshold {
							want = x
						}
					}
					equal(t, target.Query(left, right, threshold), want, arr, left, right, threshold)
				}
			}
		}
	}
}

func TestLarge(t *testing.T) {
	n := 20000
	arr := make([]int, n)
	for i := range arr {
		arr[i] = 20000
		if i%2 == 1 && i < n/2 {
			arr[i] = i
		}
	}
	within(t, 200, func() int {
		target := Constructor(arr)
		for i := range 10000 {
			equal(t, target.Query(i, n-1, (n-i)/2+1), 20000)
			equal(t, target.Query(0, n/2-1, n/4+1), -1)
		}
		return 0
	})
}
