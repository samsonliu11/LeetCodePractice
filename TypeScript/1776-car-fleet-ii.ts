// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack, Math
function getCollisionTimes(cars: number[][]): number[] {
  const times = new Array<number>(cars.length).fill(-1);
  // Cars ahead that a later car may still run into, the nearest on top.
  const ahead: number[] = [];
  for (let i = cars.length - 1; i >= 0; i--) {
    const [position, speed] = cars[i];
    while (ahead.length > 0) {
      const next = ahead[ahead.length - 1];
      const time = (cars[next][0] - position) / (speed - cars[next][1]);
      // The car ahead must be slower and must not have joined the following fleet before.
      if (speed > cars[next][1] && (times[next] < 0 || time <= times[next])) {
        times[i] = time;
        break;
      }
      ahead.pop();
    }
    ahead.push(i);
  }
  return times;
}
