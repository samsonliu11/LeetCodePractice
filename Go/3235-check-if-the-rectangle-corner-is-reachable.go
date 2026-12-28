// Time: O(c^2)
// Space: O(c)
// Topic: Geometry, Graph, Depth-First Search

func canReachCorner(xCorner int, yCorner int, circles [][]int) bool {
	// Sums of two squares stay below 4e18, so every test is exact in int64.
	covers := func(c []int, x, y int) bool {
		dx, dy := c[0]-x, c[1]-y
		return dx*dx+dy*dy <= c[2]*c[2]
	}
	touchesLeftTop := func(c []int) bool {
		return c[1] <= yCorner && c[0] <= c[2] ||
			c[0] <= xCorner && max(c[1]-yCorner, yCorner-c[1]) <= c[2] ||
			covers(c, 0, yCorner) || covers(c, xCorner, yCorner)
	}
	touchesBottomRight := func(c []int) bool {
		return c[0] <= xCorner && c[1] <= c[2] ||
			c[1] <= yCorner && max(c[0]-xCorner, xCorner-c[0]) <= c[2] ||
			covers(c, xCorner, 0) || covers(c, xCorner, yCorner)
	}
	// Two circles block jointly only when a shared point lies inside the rectangle.
	meet := func(a, b []int) bool {
		dx, dy, r := a[0]-b[0], a[1]-b[1], a[2]+b[2]
		return dx*dx+dy*dy <= r*r &&
			a[0]*b[2]+b[0]*a[2] < r*xCorner &&
			a[1]*b[2]+b[1]*a[2] < r*yCorner
	}

	// The corners are cut off exactly when circles link the left or top side to the bottom or right.
	seen := make([]bool, len(circles))
	var stack []int
	for i, c := range circles {
		if touchesLeftTop(c) {
			seen[i] = true
			stack = append(stack, i)
		}
	}
	for len(stack) > 0 {
		c := circles[stack[len(stack)-1]]
		stack = stack[:len(stack)-1]
		if touchesBottomRight(c) {
			return false
		}
		for i, other := range circles {
			if !seen[i] && meet(c, other) {
				seen[i] = true
				stack = append(stack, i)
			}
		}
	}
	return true
}
