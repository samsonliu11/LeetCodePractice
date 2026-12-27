package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minWastedSpace([]int{2, 3, 5}, [][]int{{4, 8}, {2, 8}}), 6)
	equal(t, minWastedSpace([]int{2, 3, 5}, [][]int{{1, 4}, {2, 3}, {3, 4}}), -1)
	equal(t, minWastedSpace([]int{3, 5, 8, 10, 11, 12}, [][]int{{12}, {11, 9}, {10, 5, 14}}), 9)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		top := r.pick(6, 20)
		packages, boxes := r.ints(r.between(1, 8), 1, top), make([][]int, r.between(1, 4))
		want := -1
		for i := range boxes {
			boxes[i] = r.Perm(top)[:r.between(1, 5)]
			waste := 0
			for j := range boxes[i] {
				boxes[i][j]++
			}
			for _, p := range packages {
				smallest := 1000000
				for _, b := range boxes[i] {
					if b >= p {
						smallest = min(smallest, b)
					}
				}
				waste += smallest - p
			}
			if waste < 900000 && (want < 0 || waste < want) {
				want = waste
			}
		}
		equal(t, minWastedSpace(packages, boxes), want, packages, boxes)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	packages, single, many := r.ints(n, 1, 1), r.Perm(n), make([][]int, n)
	for i := range single {
		single[i]++
		many[i] = []int{n}
	}
	equal(t, within(t, 200, func() int { return minWastedSpace(packages, [][]int{single}) }), 0)
	equal(t, within(t, 200, func() int { return minWastedSpace(packages, many) }), n*(n-1)%1_000_000_007)
}
