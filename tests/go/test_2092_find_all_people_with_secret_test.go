package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, sorted(findAllPeople(6, [][]int{{1, 2, 5}, {2, 3, 8}, {1, 5, 10}}, 1)), sorted([]int{0, 1, 2, 3, 5}))
	equal(t, sorted(findAllPeople(4, [][]int{{3, 1, 3}, {1, 2, 2}, {0, 3, 3}}, 3)), sorted([]int{0, 1, 3}))
	equal(t, sorted(findAllPeople(5, [][]int{{3, 4, 2}, {1, 2, 1}, {2, 3, 1}}, 1)), sorted([]int{0, 1, 2, 3, 4}))
}

func randomMeetings(r random, n, count, times int) [][]int {
	meetings := make([][]int, count)
	for i := range meetings {
		a := r.Intn(n)
		meetings[i] = []int{a, (a + r.between(1, n-1)) % n, r.between(1, times)}
	}
	return meetings
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		n := r.between(2, 9)
		meetings := randomMeetings(r, n, r.between(1, 14), r.between(1, 6))
		first := r.between(1, n-1)
		knows := make([]bool, n)
		knows[0], knows[first] = true, true
		for time := 1; time <= 6; time++ {
			for range n {
				for _, m := range meetings {
					if m[2] == time && (knows[m[0]] || knows[m[1]]) {
						knows[m[0]], knows[m[1]] = true, true
					}
				}
			}
		}
		var want []int
		for v, known := range knows {
			if known {
				want = append(want, v)
			}
		}
		equal(t, sorted(findAllPeople(n, meetings, first)), want, n, meetings, first)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, times := range []int{1, 300, 100000} {
		meetings := randomMeetings(r, 100000, 100000, times)
		within(t, 1000, func() []int { return findAllPeople(100000, meetings, 1) })
	}
	chain := make([][]int, 99999)
	for i := range chain {
		chain[i] = []int{i, i + 1, 1}
	}
	equal(t, len(within(t, 1000, func() []int { return findAllPeople(100000, chain, 5) })), 100000)
}
