package solution

import (
	"math"
	"strconv"
	"testing"
)

func TestExample(t *testing.T) {
	target := Constructor()
	target.Inc("hello")
	target.Inc("hello")
	equal(t, target.GetMaxKey(), "hello")
	equal(t, target.GetMinKey(), "hello")
	target.Inc("leet")
	equal(t, target.GetMaxKey(), "hello")
	equal(t, target.GetMinKey(), "leet")
}

func TestTrace(t *testing.T) {
	r := newRandom()
	for range 300 {
		target, counts := Constructor(), map[string]int{}
		keys := r.between(1, 6)
		for step := range 200 {
			key := string(rune('a' + r.Intn(keys)))
			// Drift down in the second half so that the structure empties again.
			if counts[key] > 0 && r.Intn(5) < 2+step/100 {
				target.Dec(key)
				if counts[key]--; counts[key] == 0 {
					delete(counts, key)
				}
			} else if step < 100 || r.Intn(4) == 0 {
				target.Inc(key)
				counts[key]++
			}
			if len(counts) == 0 {
				equal(t, target.GetMaxKey(), "")
				equal(t, target.GetMinKey(), "")
				continue
			}
			low, high := math.MaxInt, 0
			for _, count := range counts {
				low, high = min(low, count), max(high, count)
			}
			equal(t, counts[target.GetMaxKey()], high, counts)
			equal(t, counts[target.GetMinKey()], low, counts)
		}
	}
}

func TestLarge(t *testing.T) {
	target := Constructor()
	within(t, 150, func() int {
		for i := range 25000 {
			target.Inc(strconv.Itoa(i % 5000))
		}
		for range 24999 {
			target.Dec(target.GetMaxKey())
		}
		return 0
	})
	equal(t, target.GetMaxKey(), target.GetMinKey())
	target.Dec(target.GetMinKey())
	equal(t, target.GetMinKey(), "")
}
