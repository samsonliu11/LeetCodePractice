package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countOfPairs(3, 1, 3), []int64{6, 0, 0})
	equal(t, countOfPairs(5, 2, 4), []int64{10, 8, 2, 0, 0})
	equal(t, countOfPairs(4, 1, 1), []int64{6, 4, 2, 0})
}

func TestExhaustive(t *testing.T) {
	for n := 2; n <= 18; n++ {
		for x := 1; x <= n; x++ {
			for y := 1; y <= n; y++ {
				edges := line(n)
				if x != y {
					edges = append(edges, []int{x - 1, y - 1})
				}
				want := make([]int64, n)
				for a, row := range distances(n, edges) {
					for b, steps := range row {
						if a != b {
							want[steps-1]++
						}
					}
				}
				equal(t, countOfPairs(n, x, y), want, n, x, y)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	for _, ends := range [][2]int{{1, n}, {n, 1}, {n / 2, n / 2}, {n / 3, 2 * n / 3}, {1, 2}} {
		got := within(t, 50, func() []int64 { return countOfPairs(n, ends[0], ends[1]) })
		total := int64(0)
		for _, count := range got {
			total += count
		}
		equal(t, total, int64(n)*(n-1))
	}
	// On a full ring every house has two partners at each distance below n/2 and one at n/2.
	ring := countOfPairs(n, 1, n)
	equal(t, ring[:2], []int64{2 * n, 2 * n})
	equal(t, ring[n/2-2:n/2+1], []int64{2 * n, n, 0})
	equal(t, countOfPairs(n, 7, 7)[:2], []int64{2 * (n - 1), 2 * (n - 2)})
}
