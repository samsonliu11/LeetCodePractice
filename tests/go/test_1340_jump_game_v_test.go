package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxJumps([]int{6, 4, 14, 6, 8, 13, 9, 7, 10, 6, 12}, 2), 4)
	equal(t, maxJumps([]int{3, 3, 3, 3, 3}, 3), 1)
	equal(t, maxJumps([]int{7, 6, 5, 4, 3, 2, 1}, 1), 7)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		arr := r.ints(r.between(1, 10), 1, r.pick(3, 8, 100000))
		d := r.between(1, len(arr))
		var jump func(i int) int
		jump = func(i int) int {
			best := 0
			for j := range arr {
				if j == i || max(i-j, j-i) > d {
					continue
				}
				low, high := min(i, j), max(i, j)
				blocked := false
				for k := low; k <= high; k++ {
					blocked = blocked || k != i && arr[k] >= arr[i]
				}
				if !blocked {
					best = max(best, jump(j))
				}
			}
			return best + 1
		}
		want := 0
		for i := range arr {
			want = max(want, jump(i))
		}
		equal(t, maxJumps(arr, d), want, arr, d)
	}
}

func TestLarge(t *testing.T) {
	arr := make([]int, 1000)
	for i := range arr {
		arr[i] = 1000 - i
	}
	equal(t, within(t, 20, func() int { return maxJumps(arr, 1000) }), 1000)
	for i := range arr {
		arr[i] = 5
	}
	equal(t, maxJumps(arr, 1000), 1)
}
