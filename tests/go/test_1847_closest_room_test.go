package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, closestRoom([][]int{{2, 2}, {1, 2}, {3, 2}}, [][]int{{3, 1}, {3, 3}, {5, 2}}), []int{3, -1, 3})
	equal(t, closestRoom([][]int{{1, 4}, {2, 3}, {3, 5}, {4, 1}, {5, 2}}, [][]int{{2, 3}, {2, 4}, {2, 5}}), []int{2, 1, 3})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		rooms, queries := make([][]int, r.between(1, 9)), r.grid(6, 2, 1, 14)
		ids := r.Perm(14)
		for i := range rooms {
			rooms[i] = []int{ids[i] + 1, r.between(1, 14)}
		}
		want := make([]int, len(queries))
		for i, q := range queries {
			want[i] = -1
			for id := 14; id > 0; id-- {
				for _, room := range rooms {
					if room[0] == id && room[1] >= q[1] && (want[i] < 0 || max(id-q[0], q[0]-id) <= max(want[i]-q[0], q[0]-want[i])) {
						want[i] = id
					}
				}
			}
		}
		equal(t, closestRoom(rooms, queries), want, rooms, queries)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	rooms, queries := make([][]int, 100000), r.grid(10000, 2, 1, 10000000)
	for i := range rooms {
		rooms[i] = []int{100 * (i + 1), i + 1}
	}
	queries[0] = []int{1, 100000}
	equal(t, within(t, 500, func() []int { return closestRoom(rooms, queries) })[0], 10000000)
}
