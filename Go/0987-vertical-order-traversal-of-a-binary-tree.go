// Time: O(n log n)
// Space: O(n)
// Topic: Tree, Depth-First Search, Sorting

import (
	"cmp"
	"slices"
)

func verticalTraversal(root *TreeNode) [][]int {
	type place struct{ col, row, val int }
	var places []place
	var visit func(node *TreeNode, row, col int)
	visit = func(node *TreeNode, row, col int) {
		if node != nil {
			places = append(places, place{col, row, node.Val})
			visit(node.Left, row+1, col-1)
			visit(node.Right, row+1, col+1)
		}
	}
	visit(root, 0, 0)
	slices.SortFunc(places, func(a, b place) int {
		return cmp.Or(a.col-b.col, a.row-b.row, a.val-b.val)
	})
	var columns [][]int
	for i, p := range places {
		if i == 0 || p.col != places[i-1].col {
			columns = append(columns, nil)
		}
		last := len(columns) - 1
		columns[last] = append(columns[last], p.val)
	}
	return columns
}
