// Types that the judge predefines.
package solution

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

const null = -1 << 31

// treeOf builds a binary tree from the level-order form used in problem statements.
func treeOf(values ...int) *TreeNode {
	if len(values) == 0 || values[0] == null {
		return nil
	}
	root := &TreeNode{Val: values[0]}
	queue := []*TreeNode{root}
	for i := 1; i < len(values); queue = queue[1:] {
		for _, child := range []**TreeNode{&queue[0].Left, &queue[0].Right} {
			if i < len(values) && values[i] != null {
				*child = &TreeNode{Val: values[i]}
				queue = append(queue, *child)
			}
			i++
		}
	}
	return root
}
