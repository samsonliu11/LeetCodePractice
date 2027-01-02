package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countComponents([]int{2, 4, 8, 3, 9}, 5), 4)
	equal(t, countComponents([]int{2, 4, 8, 3, 9, 12}, 10), 2)
	equal(t, countComponents([]int{1}, 1), 1)
	equal(t, countComponents([]int{1, 1000000000}, 200000), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		top := r.between(1, 60)
		nums := r.Perm(top)[:r.between(1, min(top, 25))]
		for i := range nums {
			nums[i]++
		}
		threshold := r.between(1, 90)
		// Spread the smallest label along every edge until nothing changes.
		label := make([]int, len(nums))
		for i := range label {
			label[i] = i
		}
		for changed := true; changed; {
			changed = false
			for a, x := range nums {
				for b, y := range nums {
					multiple := x
					for multiple%y != 0 {
						multiple += x
					}
					if multiple <= threshold && label[a] < label[b] {
						label[b], changed = label[a], true
					}
				}
			}
		}
		want := 0
		for i, l := range label {
			if i == l {
				want++
			}
		}
		equal(t, countComponents(nums, threshold), want, nums, threshold)
	}
}

func TestLarge(t *testing.T) {
	const n, threshold = 100000, 200000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = i + 1
	}
	equal(t, within(t, 250, func() int { return countComponents(nums, threshold) }), 1)
	// Above half the threshold no two values share a multiple in range.
	for i := range nums {
		nums[i] = threshold/2 + 1 + i
	}
	equal(t, within(t, 100, func() int { return countComponents(nums, threshold) }), n)
	for i := range nums {
		nums[i] = 1000000000 - i
	}
	equal(t, within(t, 100, func() int { return countComponents(nums, threshold) }), n)
}
