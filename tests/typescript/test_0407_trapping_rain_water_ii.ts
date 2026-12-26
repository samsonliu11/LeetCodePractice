import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { trapRainWater } from "./solution.js";

function brute(heightMap: number[][]): number {
  const [m, n] = [heightMap.length, heightMap[0].length];
  const edge = (i: number, j: number): boolean => i === 0 || j === 0 || i === m - 1 || j === n - 1;
  const water = heightMap.map((row, i) => row.map((height, j) => (edge(i, j) ? height : 1e9)));
  for (let changed = true; changed; ) {
    changed = false;
    for (let i = 1; i < m - 1; i++) {
      for (let j = 1; j < n - 1; j++) {
        const lowest = Math.min(water[i - 1][j], water[i + 1][j], water[i][j - 1], water[i][j + 1]);
        const level = Math.max(heightMap[i][j], Math.min(water[i][j], lowest));
        if (level !== water[i][j]) changed = true;
        water[i][j] = level;
      }
    }
  }
  return water.flat().reduce((sum, level, i) => sum + level - heightMap[Math.floor(i / n)][i % n], 0);
}

test("examples", () => {
  equal(trapRainWater([[1, 4, 3, 1, 3, 2], [3, 2, 1, 3, 2, 4], [2, 3, 3, 2, 3, 1]]), 4);
  equal(trapRainWater([[3, 3, 3, 3, 3], [3, 2, 2, 2, 3], [3, 2, 1, 2, 3], [3, 2, 2, 2, 3], [3, 3, 3, 3, 3]]), 10);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const [m, n] = [r.int(1, 7), r.int(1, 7)];
    const heightMap = range(m).map(() => r.ints(n, 0, r.pick([2, 9, 20000])));
    equal(trapRainWater(heightMap), brute(heightMap), heightMap);
  }
});

test("large", () => {
  const n = 200;
  const bowl: number[][] = range(n).map((i) => range(n).map((j) => (Math.min(i, j, n - 1 - i, n - 1 - j) === 0 ? 20000 : 0)));
  equal(within(2000, () => trapRainWater(bowl)), 198 * 198 * 20000);
  bowl[0][5] = 0;
  bowl[1][5] = 1;
  equal(within(2000, () => trapRainWater(bowl)), 198 * 198 - 1);
});
