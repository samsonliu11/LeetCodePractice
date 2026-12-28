package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minSkips([]int{1, 3, 2}, 4, 2), 1)
	equal(t, minSkips([]int{7, 3, 5, 5}, 2, 10), 2)
	equal(t, minSkips([]int{7, 3, 5, 5}, 1, 10), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 8)
		dist, speed := r.ints(n, 1, 12), r.between(1, 9)
		total := 0
		for _, d := range dist {
			total += d
		}
		hours, want := max(1, total/speed+r.between(-1, 4)), -1
		for mask := range 1 << (n - 1) {
			time := 0
			for i, d := range dist {
				time += d
				if i < n-1 && mask>>i&1 == 0 {
					for time%speed != 0 {
						time++
					}
				}
			}
			if skips := bits.OnesCount(uint(mask)); time <= hours*speed && (want < 0 || skips < want) {
				want = skips
			}
		}
		equal(t, minSkips(dist, speed, hours), want, dist, speed, hours)
	}
}

func TestLarge(t *testing.T) {
	dist := make([]int, 1000)
	for i := range dist {
		dist[i] = 1
	}
	equal(t, within(t, 50, func() int { return minSkips(dist, 1000, 1) }), 999)
	equal(t, within(t, 50, func() int { return minSkips(dist, 1000000, 1000) }), 0)
	for i := range dist {
		dist[i] = 100000
	}
	equal(t, minSkips(dist, 1, 10000000), -1)
	equal(t, minSkips(dist, 10, 10000000), 0)
}
