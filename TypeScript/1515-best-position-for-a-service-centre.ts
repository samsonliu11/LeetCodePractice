// Time: O(n * log^2(C / e)) for coordinates up to C and precision e
// Space: O(1)
// Topic: Geometry, Ternary Search
function getMinDistSum(positions: number[][]): number {
  const minimize = (cost: (x: number) => number): number => {
    let low = 0;
    let high = 100;
    // Each round keeps two thirds of the range, which ends below 10^-8.
    for (let round = 0; round < 60; round++) {
      const third = (high - low) / 3;
      if (cost(low + third) < cost(high - third)) high -= third;
      else low += third;
    }
    return cost((low + high) / 2);
  };
  // The sum of distances is convex, and so is its minimum over y as a function of x.
  return minimize((x) =>
    minimize((y) => {
      let sum = 0;
      for (const [a, b] of positions) sum += Math.sqrt((a - x) * (a - x) + (b - y) * (b - y));
      return sum;
    }),
  );
}
