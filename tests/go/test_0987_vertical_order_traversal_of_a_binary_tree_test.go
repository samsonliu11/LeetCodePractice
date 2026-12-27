package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, verticalTraversal(treeOf(3, 9, 20, null, null, 15, 7)), [][]int{{9}, {3, 15}, {20}, {7}})
	equal(t, verticalTraversal(treeOf(1, 2, 3, 4, 5, 6, 7)), [][]int{{4}, {2}, {1, 5, 6}, {3}, {7}})
	equal(t, verticalTraversal(treeOf(1, 2, 3, 4, 6, 5, 7)), [][]int{{4}, {2}, {1, 5, 6}, {3}, {7}})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 12)
		nodes, spots := []*TreeNode{{Val: r.between(0, 5)}}, [][2]int{{0, 0}}
		for len(nodes) < n {
			i := r.Intn(len(nodes))
			child := &TreeNode{Val: r.between(0, 5)}
			if r.Intn(2) == 0 && nodes[i].Left == nil {
				nodes[i].Left = child
				spots = append(spots, [2]int{spots[i][0] + 1, spots[i][1] - 1})
			} else if nodes[i].Right == nil {
				nodes[i].Right = child
				spots = append(spots, [2]int{spots[i][0] + 1, spots[i][1] + 1})
			} else {
				continue
			}
			nodes = append(nodes, child)
		}
		var want [][]int
		for col := -n; col <= n; col++ {
			var column []int
			for row := range n {
				for val := range 6 {
					for i, spot := range spots {
						if spot == [2]int{row, col} && nodes[i].Val == val {
							column = append(column, val)
						}
					}
				}
			}
			if column != nil {
				want = append(want, column)
			}
		}
		equal(t, verticalTraversal(nodes[0]), want, spots)
	}
}

func TestLarge(t *testing.T) {
	root := &TreeNode{}
	for node, i := root, 1; i < 1000; i++ {
		node.Left = &TreeNode{Val: i}
		node = node.Left
	}
	got := within(t, 100, func() [][]int { return verticalTraversal(root) })
	equal(t, len(got), 1000)
	equal(t, got[0], []int{999})
}
