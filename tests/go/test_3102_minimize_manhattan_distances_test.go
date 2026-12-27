package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minimumDistance([][]int{{3, 10}, {5, 15}, {10, 2}, {4, 4}}), 12)
	equal(t, minimumDistance([][]int{{1, 1}, {1, 1}, {1, 1}}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		points, want := r.grid(r.between(3, 9), 2, 1, r.pick(4, 20, 100000000)), 1<<60
		for skipped := range points {
			longest := 0
			for i, p := range points {
				for j, q := range points {
					if i != skipped && j != skipped {
						longest = max(longest, max(p[0]-q[0], q[0]-p[0])+max(p[1]-q[1], q[1]-p[1]))
					}
				}
			}
			want = min(want, longest)
		}
		equal(t, minimumDistance(points), want, points)
	}
}

func TestLarge(t *testing.T) {
	points := newRandom().grid(100000, 2, 5, 5)
	points[0] = []int{100000000, 100000000}
	equal(t, within(t, 50, func() int { return minimumDistance(points) }), 0)
	points[1] = []int{1, 1}
	equal(t, minimumDistance(points), 8)
}
