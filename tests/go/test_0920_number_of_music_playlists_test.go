package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numMusicPlaylists(3, 3, 1), 6)
	equal(t, numMusicPlaylists(2, 3, 0), 6)
	equal(t, numMusicPlaylists(2, 3, 1), 2)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 4; n++ {
		for goal := n; goal <= 7; goal++ {
			for k := range n {
				want := 0
				list := []int{}
				var play func()
				play = func() {
					if len(list) == goal {
						used := map[int]bool{}
						for _, song := range list {
							used[song] = true
						}
						if len(used) == n {
							want++
						}
						return
					}
					for song := range n {
						if !slices.Contains(list[max(0, len(list)-k):], song) {
							list = append(list, song)
							play()
							list = list[:len(list)-1]
						}
					}
				}
				play()
				equal(t, numMusicPlaylists(n, goal, k), want, n, goal, k)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	const mod = 1_000_000_007
	factorial := 1
	for i := 1; i <= 100; i++ {
		factorial = factorial * i % mod
	}
	equal(t, numMusicPlaylists(100, 100, 99), factorial)
	equal(t, numMusicPlaylists(1, 100, 0), 1)
	equal(t, numMusicPlaylists(50, 100, 49), numMusicPlaylists(50, 50, 0))
}
