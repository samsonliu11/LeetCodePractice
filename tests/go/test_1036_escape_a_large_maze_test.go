package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, isEscapePossible([][]int{{0, 1}, {1, 0}}, []int{0, 0}, []int{0, 2}), false)
	equal(t, isEscapePossible([][]int{}, []int{0, 0}, []int{999999, 999999}), true)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[bool]int{}
	for round := 0; round < 3000; round++ {
		// Everything happens near one corner; the outer ring of the box is free.
		const box = 7
		mirrored := r.Intn(2) == 0
		place := func(cell int) []int {
			x, y := cell/box, cell%box
			if mirrored {
				return []int{999999 - x, y}
			}
			return []int{x, y}
		}
		walls := map[int]bool{}
		for range r.between(4, 18) {
			walls[r.Intn(5)*box+r.Intn(5)] = true
		}
		source, target := r.Intn(box*box), r.Intn(box*box)
		if source == target || walls[source] || walls[target] {
			continue
		}
		var blocked [][]int
		for cell := range walls {
			blocked = append(blocked, place(cell))
		}
		reached := map[int]bool{source: true}
		for range box * box {
			for cell := range box * box {
				for _, next := range []int{cell - box, cell + box, cell - 1, cell + 1} {
					adjacent := next >= 0 && next < box*box && (next/box == cell/box || next%box == cell%box)
					if reached[cell] && adjacent && !walls[next] {
						reached[next] = true
					}
				}
			}
		}
		seen[reached[target]]++
		equal(t, isEscapePossible(blocked, place(source), place(target)), reached[target], blocked, place(source), place(target))
	}
	ok(t, seen[true] > 300 && seen[false] > 100, seen)
}

func TestLarge(t *testing.T) {
	// A diagonal of 200 squares cuts off a corner of 19900 squares, the largest possible area.
	var blocked [][]int
	for i := range 200 {
		blocked = append(blocked, []int{i, 199 - i})
	}
	equal(t, within(t, 200, func() bool { return isEscapePossible(blocked, []int{0, 0}, []int{999999, 999999}) }), false)
	equal(t, within(t, 200, func() bool { return isEscapePossible(blocked, []int{999999, 999999}, []int{0, 0}) }), false)
	equal(t, within(t, 200, func() bool { return isEscapePossible(blocked[1:], []int{0, 0}, []int{999999, 999999}) }), true)
	equal(t, isEscapePossible(nil, []int{0, 0}, []int{0, 1}), true)
}
