// Time: O(n)
// Space: O(n)
// Topic: Dynamic Programming, Sliding Window, Prefix Sum
function boxDelivering(boxes: number[][], portsCount: number, maxBoxes: number, maxWeight: number): number {
  // best[i] is the least number of trips for the first i boxes, which never decreases with i.
  const best = [0];
  let start = 0;
  let weight = 0;
  // Port changes between consecutive boxes of the load start..end.
  let changes = 0;
  boxes.forEach(([port, boxWeight], end) => {
    weight += boxWeight;
    if (end > 0 && port !== boxes[end - 1][0]) changes++;
    const drop = (): void => {
      weight -= boxes[start][1];
      if (start < end && boxes[start][0] !== boxes[start + 1][0]) changes--;
      start++;
    };
    while (end - start >= maxBoxes || weight > maxWeight) drop();
    // Starting later is at least as good as long as the earlier boxes cost nothing extra.
    while (start < end && best[start] === best[start + 1]) drop();
    best.push(best[start] + changes + 2);
  });
  return best[boxes.length];
}
