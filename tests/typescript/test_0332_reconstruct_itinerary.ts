import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { findItinerary } from "./solution.js";

function brute(tickets: string[][]): string[] {
  let best: string[] = [];
  const visit = (route: string[], rest: string[][]): void => {
    if (rest.length === 0 && (best.length === 0 || route.join("") < best.join(""))) best = route;
    rest.forEach(([from, to], i) => {
      if (from === route[route.length - 1]) visit([...route, to], rest.filter((_, k) => k !== i));
    });
  };
  visit(["JFK"], tickets);
  return best;
}

test("examples", () => {
  equal(findItinerary([["MUC", "LHR"], ["JFK", "MUC"], ["SFO", "SJC"], ["LHR", "SFO"]]), ["JFK", "MUC", "LHR", "SFO", "SJC"]);
  equal(findItinerary([["JFK", "SFO"], ["JFK", "ATL"], ["SFO", "ATL"], ["ATL", "JFK"], ["ATL", "SFO"]]), ["JFK", "ATL", "JFK", "SFO", "ATL", "SFO"]);
});

test("random walks", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const airports = ["JFK", "AAA", "ABC", "KUL", "ZRH"].slice(0, r.int(2, 5));
    const tickets: string[][] = [];
    let at = "JFK";
    for (let i = r.int(1, 7); i > 0; i--) {
      const to = r.pick(airports.filter((airport) => airport !== at));
      tickets.push([at, to]);
      at = to;
    }
    r.shuffle(tickets);
    equal(findItinerary(tickets), brute(tickets), tickets);
  }
});

test("large", () => {
  const loop = range(300).map((i) => (i % 2 ? ["ANU", "JFK"] : ["JFK", "ANU"]));
  equal(within(2000, () => findItinerary(loop)).length, 301);
});
