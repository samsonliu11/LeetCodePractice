package solution

import (
	"slices"
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countGoodIntegers(3, 5), int64(27))
	equal(t, countGoodIntegers(1, 4), int64(2))
	equal(t, countGoodIntegers(5, 6), int64(2468))
}

func TestExhaustive(t *testing.T) {
	for n, low := 1, 1; n <= 5; n, low = n+1, low*10 {
		for k := 1; k <= 9; k++ {
			key := func(x int) string {
				digits := strings.Split(strconv.Itoa(x), "")
				slices.Sort(digits)
				return strings.Join(digits, "")
			}
			good := map[string]bool{}
			for x := low; x < 10*low; x++ {
				text := strconv.Itoa(x)
				mirrored := x%k == 0
				for i := range text {
					mirrored = mirrored && text[i] == text[n-1-i]
				}
				if mirrored {
					good[key(x)] = true
				}
			}
			want := int64(0)
			for x := low; x < 10*low; x++ {
				if good[key(x)] {
					want++
				}
			}
			equal(t, countGoodIntegers(n, k), want, n, k)
		}
	}
}

func TestLarge(t *testing.T) {
	// For k = 1 count multisets of ten digits in which every digit is even.
	want := int64(0)
	var place func(digit, left, ways, zeros int)
	place = func(digit, left, ways, zeros int) {
		if digit == 10 {
			if left == 0 {
				want += int64(ways * (10 - zeros) / 10)
			}
			return
		}
		for count := 0; count <= left; count += 2 {
			choose := 1
			for i := range count {
				choose = choose * (left - i) / (i + 1)
			}
			next := zeros
			if digit == 0 {
				next = count
			}
			place(digit+1, left-count, ways*choose, next)
		}
	}
	place(0, 10, 1, 0)
	equal(t, within(t, 150, func() int64 { return countGoodIntegers(10, 1) }), want)
}
