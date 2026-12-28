package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, oddEvenJumps([]int{10, 13, 12, 14, 15}), 2)
	equal(t, oddEvenJumps([]int{2, 3, 1, 1, 4}), 3)
	equal(t, oddEvenJumps([]int{5, 1, 3, 4, 2}), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		arr := r.ints(r.between(1, 12), 0, r.pick(2, 8, 99999))
		want := 0
		for start := range arr {
			at := start
			for jump := 1; at >= 0; jump++ {
				if at == len(arr)-1 {
					want++
					break
				}
				to := -1
				for j := at + 1; j < len(arr); j++ {
					if jump%2 == 1 && arr[j] >= arr[at] && (to < 0 || arr[j] < arr[to]) ||
						jump%2 == 0 && arr[j] <= arr[at] && (to < 0 || arr[j] > arr[to]) {
						to = j
					}
				}
				at = to
			}
		}
		equal(t, oddEvenJumps(arr), want, arr)
	}
}

func TestLarge(t *testing.T) {
	n := 20000
	same, falling := make([]int, n), make([]int, n)
	for i := range n {
		falling[i] = n - i
	}
	equal(t, within(t, 100, func() int { return oddEvenJumps(same) }), n)
	equal(t, within(t, 100, func() int { return oddEvenJumps(falling) }), 1)
}
