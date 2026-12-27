// Time: O((n + q) * log n)
// Space: O(n)
// Topic: Binary Indexed Tree, Array, Design

import (
	"math/bits"
	"slices"
)

type fenwick []int

func (f fenwick) add(i, x int) {
	for ; i < len(f); i += i & -i {
		f[i] += x
	}
}

func (f fenwick) sum(i int) int {
	total := 0
	for ; i > 0; i &= i - 1 {
		total += f[i]
	}
	return total
}

// kth returns the smallest index whose prefix sum reaches k.
func (f fenwick) kth(k int) int {
	at := 0
	for step := 1 << (bits.Len(uint(len(f))) - 1); step > 0; step /= 2 {
		if at+step < len(f) && f[at+step] < k {
			at += step
			k -= f[at]
		}
	}
	return at + 1
}

func numberOfAlternatingGroups(colors []int, queries [][]int) []int {
	n := len(colors)
	colors = slices.Clone(colors)
	// A break at i means tile i equals the next tile. Breaks cut the circle into maximal
	// alternating runs, which are indexed by length.
	breaks, runs, tiles := make(fenwick, n+1), make(fenwick, n+1), make(fenwick, n+1)
	isBreak := make([]bool, n)
	total := 0
	record := func(from, to, sign int) {
		length := (to-from+n-1)%n + 1
		runs.add(length, sign)
		tiles.add(length, sign*length)
	}
	toggle := func(i int) {
		sign := 1
		if isBreak[i] {
			sign = -1
			breaks.add(i+1, -1)
			total--
		}
		if total > 0 {
			before := breaks.sum(i)
			previous := breaks.kth((before+total-1)%total+1) - 1
			next := breaks.kth(before%total+1) - 1
			record(previous, next, -sign)
			record(previous, i, sign)
			record(i, next, sign)
		} else {
			record(i, i, sign)
		}
		if sign > 0 {
			breaks.add(i+1, 1)
			total++
		}
		isBreak[i] = sign > 0
	}
	refresh := func(i int) {
		if (colors[i] == colors[(i+1)%n]) != isBreak[i] {
			toggle(i)
		}
	}
	for i := range colors {
		refresh(i)
	}
	answer := []int{}
	for _, q := range queries {
		if q[0] == 2 {
			colors[q[1]] = q[2]
			refresh((q[1] + n - 1) % n)
			refresh(q[1])
		} else if total == 0 {
			answer = append(answer, n)
		} else {
			// A run of length L holds L-size+1 groups.
			size := q[1]
			count := total - runs.sum(size-1)
			answer = append(answer, n-tiles.sum(size-1)-count*(size-1))
		}
	}
	return answer
}
