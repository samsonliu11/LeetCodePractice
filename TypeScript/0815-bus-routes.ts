// Time: O(S) for S total route stops
// Space: O(S)
// Topic: Hash Table, Graph, Breadth-First Search
function numBusesToDestination(routes: number[][], source: number, target: number): number {
  if (source === target) return 0;
  const routesAt = new Map<number, number[]>();
  routes.forEach((stops, route) => {
    for (const stop of stops) {
      const list = routesAt.get(stop);
      if (list) list.push(route);
      else routesAt.set(stop, [route]);
    }
  });

  const boarded = new Uint8Array(routes.length);
  let stops = [source];
  for (let buses = 1; stops.length > 0; buses++) {
    const next: number[] = [];
    for (const stop of stops) {
      for (const route of routesAt.get(stop) ?? []) {
        if (boarded[route]) continue;
        boarded[route] = 1;
        for (const reached of routes[route]) {
          if (reached === target) return buses;
          next.push(reached);
        }
      }
      // Every route through this stop is boarded now, so it never needs another scan.
      routesAt.delete(stop);
    }
    stops = next;
  }
  return -1;
}
