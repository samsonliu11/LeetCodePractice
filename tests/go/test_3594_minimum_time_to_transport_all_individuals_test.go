package solution

import (
	"math"
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	near(t, minTime(1, 1, 2, []int{5}, []float64{1, 1.3}), 5, 1e-5)
	near(t, minTime(3, 2, 3, []int{2, 5, 8}, []float64{1, 1.5, 0.75}), 14.5, 1e-5)
	near(t, minTime(2, 1, 2, []int{10, 10}, []float64{2, 2}), -1, 1e-5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 150 {
		n, k, m := r.between(1, 4), r.between(1, 3), r.between(1, 3)
		time, mul := r.ints(n, 1, r.pick(5, 100)), make([]float64, m)
		for i := range mul {
			mul[i] = float64(r.between(50, 200)) / 100
		}
		// Relax single crossings between (camp, stage, side) until nothing changes.
		type state struct{ camp, stage, side int }
		full := 1<<n - 1
		reached := map[state]float64{{full, 0, 0}: 0}
		for changed := true; changed; {
			changed = false
			for at, spent := range reached {
				for group := 1; group <= full; group++ {
					size := bits.OnesCount(uint(group))
					if at.side == 0 && (group&at.camp != group || size > k) || at.side == 1 && (group&at.camp != 0 || size != 1 || at.camp == 0) {
						continue
					}
					longest := 0
					for i, x := range time {
						if group>>i&1 == 1 {
							longest = max(longest, x)
						}
					}
					duration := float64(longest) * mul[at.stage]
					next := state{at.camp ^ group, (at.stage + int(math.Floor(duration))) % m, 1 - at.side}
					if known, found := reached[next]; !found || spent+duration < known-1e-9 {
						reached[next] = spent + duration
						changed = true
					}
				}
			}
		}
		want := -1.0
		for at, spent := range reached {
			if at.camp == 0 && (want < 0 || spent < want) {
				want = spent
			}
		}
		near(t, minTime(n, k, m, time, mul), want, 1e-5, n, k, m, time, mul)
	}
}

func TestLarge(t *testing.T) {
	time := []int{100, 91, 83, 74, 65, 56, 47, 38, 29, 20, 11, 2}
	mul := []float64{0.5, 2, 1.3, 0.7, 1.1}
	within(t, 1500, func() float64 { return minTime(12, 5, 5, time, mul) })
	within(t, 1500, func() float64 { return minTime(12, 2, 5, time, mul) })
	near(t, minTime(12, 1, 5, time, mul), -1, 1e-5)
	for i := range time {
		time[i] = 10
	}
	// Five cross, one returns: 12 people need three crossings and two returns.
	near(t, minTime(12, 5, 1, time, []float64{1}), 50, 1e-5)
}
