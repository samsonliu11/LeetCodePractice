// Time: O(3^n * m * log(2^n * m))
// Space: O(2^n * m + pushed states)
// Topic: Graph, Shortest Path, Bitmask, Heap

import (
	"container/heap"
	"math"
	"math/bits"
)

func minTime(n int, k int, m int, time []int, mul []float64) float64 {
	full := 1<<n - 1
	slowest := make([]float64, full+1)
	for group := 1; group <= full; group++ {
		person := bits.TrailingZeros(uint(group))
		slowest[group] = max(slowest[group&(group-1)], float64(time[person]))
	}
	// A state is the set still at the camp and the stage, with the boat at the camp.
	best := make([]float64, (full+1)*m)
	for i := range best {
		best[i] = math.Inf(1)
	}
	queue := &trips{{0, full * m}}
	best[full*m] = 0
	for queue.Len() > 0 {
		at := heap.Pop(queue).(trip)
		camp, stage := at.state/m, at.state%m
		if camp == 0 {
			return at.time
		}
		if at.time > best[at.state] {
			continue
		}
		for group := camp; group > 0; group = (group - 1) & camp {
			if bits.OnesCount(uint(group)) > k {
				continue
			}
			crossing := slowest[group] * mul[stage]
			left, there := camp^group, (stage+int(crossing))%m
			if left == 0 {
				if arrival := at.time + crossing; arrival < best[there] {
					best[there] = arrival
					heap.Push(queue, trip{arrival, there})
				}
				continue
			}
			// Somebody from the other side brings the boat back.
			for across := full ^ left; across > 0; across &= across - 1 {
				person := bits.TrailingZeros(uint(across))
				back := float64(time[person]) * mul[there]
				next := (left|1<<person)*m + (there+int(back))%m
				if arrival := at.time + crossing + back; arrival < best[next] {
					best[next] = arrival
					heap.Push(queue, trip{arrival, next})
				}
			}
		}
	}
	return -1
}

type trip struct {
	time  float64
	state int
}

type trips []trip

func (h trips) Len() int           { return len(h) }
func (h trips) Less(i, j int) bool { return h[i].time < h[j].time }
func (h trips) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *trips) Push(x any)        { *h = append(*h, x.(trip)) }
func (h *trips) Pop() any {
	old := *h
	last := old[len(old)-1]
	*h = old[:len(old)-1]
	return last
}
