package solution

import (
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numberOfPowerfulInt(int64(1), int64(6000), 4, "124"), int64(5))
	equal(t, numberOfPowerfulInt(int64(15), int64(215), 6, "10"), int64(2))
	equal(t, numberOfPowerfulInt(int64(1000), int64(2000), 4, "3000"), int64(0))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 400; round++ {
		limit := r.between(1, 9)
		digits := "0123456789"[:limit+1]
		start := r.between(1, 30000)
		finish := r.between(start, 30000)
		s := digits[r.between(1, limit):][:1] + r.text(r.between(0, len(strconv.Itoa(finish))-1), digits)
		want := int64(0)
		for x := start; x <= finish; x++ {
			text := strconv.Itoa(x)
			if strings.HasSuffix(text, s) && strings.Trim(text, digits) == "" {
				want++
			}
		}
		equal(t, numberOfPowerfulInt(int64(start), int64(finish), limit, s), want, start, finish, limit, s)
	}
}

func TestLarge(t *testing.T) {
	equal(t, numberOfPowerfulInt(1, 1000000000000000, 9, "1"), 100000000000000)
	equal(t, numberOfPowerfulInt(1, 1000000000000000, 1, "1"), 1<<14)
	equal(t, numberOfPowerfulInt(1000000000000000, 1000000000000000, 1, "1000000000000000"), 1)
}
