// Time: O(log(max(tx, ty)))
// Space: O(1)
// Topic: Math, Number Theory
function reachingPoints(sx: number, sy: number, tx: number, ty: number): boolean {
  // Going backwards is forced: the larger coordinate is the one that grew last.
  while (tx > sx && ty > sy) {
    if (tx > ty) tx %= ty;
    else ty %= tx;
  }
  if (tx === sx) return ty >= sy && (ty - sy) % sx === 0;
  return ty === sy && tx >= sx && (tx - sx) % sy === 0;
}
