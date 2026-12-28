package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minMaxWaitingTime([]int{6, 8, 4, 6, 5}, []int{16, 13}), 6)
	equal(t, minMaxWaitingTime([]int{10, 15}, []int{12, 17}), 0)
	equal(t, minMaxWaitingTime([]int{10, 5}, []int{8, 8}), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		demand := r.ints(r.between(1, 9), 1, r.pick(4, 10, 20))
		fuel := r.ints(2, 1, r.pick(15, 50))
		served, want := 0, -1
		// Try every assignment with explicit clocks.
		var play func(i, now, worst int, left, free [2]int)
		play = func(i, now, worst int, left, free [2]int) {
			if i > served || i == served && i > 0 && worst < want {
				served, want = i, worst
			}
			if i == len(demand) {
				return
			}
			for j := range 2 {
				if left[j] >= demand[i] {
					l, f := left, free
					start := max(now, f[j])
					l[j] -= demand[i]
					f[j] = start + demand[i]
					play(i+1, start, max(worst, start-now), l, f)
				}
			}
		}
		play(0, 0, 0, [2]int{fuel[0], fuel[1]}, [2]int{})
		equal(t, minMaxWaitingTime(demand, fuel), want, demand, fuel)
	}
}

func TestLarge(t *testing.T) {
	demand := make([]int, 50)
	for i := range demand {
		demand[i] = 2
	}
	equal(t, within(t, 50, func() int { return minMaxWaitingTime(demand, []int{50, 50}) }), 2)
	demand[0] = 20
	equal(t, minMaxWaitingTime(demand[:1], []int{1, 20}), 0)
	equal(t, minMaxWaitingTime(demand[:2], []int{19, 19}), -1)
}
