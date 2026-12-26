// Time: O(E log E)
// Space: O(E)
// Topic: Graph, Sorting, Eulerian Path
function findItinerary(tickets: string[][]): string[] {
  const flights = new Map<string, string[]>();
  for (const [from, to] of tickets) {
    const targets = flights.get(from);
    if (targets) targets.push(to);
    else flights.set(from, [to]);
  }
  // Destinations are popped from the end, smallest name first.
  for (const targets of flights.values()) targets.sort().reverse();

  const route: string[] = [];
  const stack = ["JFK"];
  while (stack.length > 0) {
    const next = flights.get(stack[stack.length - 1])?.pop();
    if (next !== undefined) {
      stack.push(next);
    } else {
      // An airport without unused tickets closes the itinerary from the back.
      route.push(stack.pop() ?? "");
    }
  }
  return route.reverse();
}
