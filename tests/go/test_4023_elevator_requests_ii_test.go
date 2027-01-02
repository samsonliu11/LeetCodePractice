package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, elevatorRequests(6, 4, []int{1, 5}), 6)
	equal(t, elevatorRequests(8, 3, []int{3, 7, 1}), 10)
	equal(t, elevatorRequests(10, 5, []int{0, 2, 9}), 22)
	equal(t, elevatorRequests(1, 0, []int{0}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		n := r.between(1, r.pick(10, 50, 1000000000))
		start := r.Intn(n)
		seen := map[int]bool{}
		for range r.between(1, 7) {
			seen[r.Intn(n)] = true
		}
		var requests []int
		for floor := range seen {
			requests = append(requests, floor)
		}
		requests = sorted(requests)
		r.Shuffle(len(requests), func(i, j int) { requests[i], requests[j] = requests[j], requests[i] })
		// Visiting in a fixed order never beats the true arrival times, and the best order meets them.
		want := 1 << 60
		permute(append([]int(nil), requests...), func(order []int) {
			at, now, total := start, 0, 0
			for _, floor := range order {
				now += max(floor-at, at-floor)
				total += now
				at = floor
			}
			want = min(want, total)
		})
		equal(t, elevatorRequests(n, start, requests), int64(want), n, start, requests)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const m = 1500
	// All requests on one side are served in a single run.
	requests, total := make([]int, m), 0
	for i := range requests {
		requests[i] = 999999999 - i
		total += requests[i]
	}
	equal(t, within(t, 60, func() int64 { return elevatorRequests(1000000000, 0, requests) }), int64(total))
	// From the middle of a symmetric block, sweeping one side and then the other is best.
	const middle = 500000000
	for i := range m / 2 {
		requests[2*i], requests[2*i+1] = middle-i-1, middle+i+1
	}
	side := m / 2 * (m/2 + 1) / 2
	equal(t, within(t, 60, func() int64 { return elevatorRequests(1000000000, middle, requests) }), int64(side+m/2*m+side))
	for i := range requests {
		requests[i] = i*600000 + r.Intn(600000)
	}
	within(t, 60, func() int64 { return elevatorRequests(1000000000, r.Intn(1000000000), requests) })
}
