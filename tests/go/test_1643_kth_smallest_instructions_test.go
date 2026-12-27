package solution

import (
	"math/bits"
	"slices"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, kthSmallestPath([]int{2, 3}, 1), "HHHVV")
	equal(t, kthSmallestPath([]int{2, 3}, 2), "HHVHV")
	equal(t, kthSmallestPath([]int{2, 3}, 3), "HHVVH")
}

func TestExhaustive(t *testing.T) {
	for rows := 1; rows <= 5; rows++ {
		for cols := 1; cols <= 5; cols++ {
			var all []string
			for mask := range 1 << (rows + cols) {
				if bits.OnesCount(uint(mask)) == rows {
					path := make([]byte, rows+cols)
					for i := range path {
						path[i] = "HV"[mask>>i&1]
					}
					all = append(all, string(path))
				}
			}
			slices.Sort(all)
			for i, want := range all {
				equal(t, kthSmallestPath([]int{rows, cols}, i+1), want, rows, cols, i+1)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	h, v := strings.Repeat("H", 15), strings.Repeat("V", 15)
	equal(t, kthSmallestPath([]int{15, 15}, 155117520), v+h)
	equal(t, kthSmallestPath([]int{15, 15}, 1), h+v)
}
