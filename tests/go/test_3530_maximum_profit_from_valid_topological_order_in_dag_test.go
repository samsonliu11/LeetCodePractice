package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxProfit(2, [][]int{{0, 1}}, []int{2, 3}), 8)
	equal(t, maxProfit(3, [][]int{{0, 1}, {0, 2}}, []int{1, 6, 3}), 25)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 400; round++ {
		n := r.between(1, 7)
		label, score := r.Perm(n), r.ints(n, 1, r.pick(3, 100000))
		percent := r.between(0, 60)
		edges := [][]int{}
		for a := range n {
			for b := range a {
				if r.Intn(100) < percent {
					edges = append(edges, []int{label[b], label[a]})
				}
			}
		}
		want, place := 0, make([]int, n)
		var order func(position, total int)
		order = func(position, total int) {
			if position > n {
				want = max(want, total)
				return
			}
			for v := range n {
				ready := place[v] == 0
				for _, e := range edges {
					ready = ready && (e[1] != v || place[e[0]] != 0)
				}
				if ready {
					place[v] = position
					order(position+1, total+position*score[v])
					place[v] = 0
				}
			}
		}
		order(1, 0)
		equal(t, maxProfit(n, edges, score), want, n, edges, score)
	}
}

func TestLarge(t *testing.T) {
	score := make([]int, 22)
	var chain [][]int
	for i := range score {
		score[i] = 100000
		if i > 0 {
			chain = append(chain, []int{i, i - 1})
		}
	}
	equal(t, within(t, 3000, func() int { return maxProfit(22, nil, score) }), 100000*253)
	equal(t, within(t, 1000, func() int { return maxProfit(22, chain, score) }), 100000*253)
}
